// Increase recursion limit for deep parsing
#![recursion_limit = "256"]

use clap::Parser as ClapParser;
use inotoc::{Lexer, Parser as InotoParser, CodeGenerator, HyperPointerOps};
use std::fs;

/// Inoto Compiler - High-performance compiler written in Rust
#[derive(ClapParser, Debug)]
#[command(name = "inotoc")]
#[command(about = "Inoto Compiler - Bootstrap implementation in Rust", long_about = None)]
struct Args {
    /// Input .ki file
    #[arg(short, long)]
    input: String,

    /// Output file (default: input.cpp)
    #[arg(short, long)]
    output: Option<String>,

    /// Enable debug mode (print tokens and AST)
    #[arg(short, long)]
    debug: bool,

    /// Enable assembly optimizations
    #[arg(short, long)]
    optimize: bool,
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let args = Args::parse();
    
    // Read input file
    let source = fs::read_to_string(&args.input)
        .map_err(|e| format!("Failed to read input file: {}", e))?;
    
    println!("🚀 Compiling: {}", args.input);
    
    // Detect CPU features
    let cpu_features = HyperPointerOps::detect_cpu_features();
    println!("🔧 CPU Features: {:?}", cpu_features);
    
    // Lexical analysis
    println!("📝 Lexical analysis...");
    let mut lexer = Lexer::new(source.clone());
    let tokens = lexer.tokenize();
    let token_count = tokens.len() - 1; // -1 for EOF
    
    if args.debug {
        println!("📋 Token count: {}", token_count);
    }
    
    // Parsing
    println!("🌳 Parsing...");
    let mut parser = InotoParser::new(tokens);
    let program = parser.parse()?;
    
    if args.debug {
        println!("🏗️  AST:");
        println!("Program with {} declarations", program.declarations.len());
    }
    
    // Code generation
    println!("⚙️  Code generation...");
    let mut codegen = CodeGenerator::new();
    let output_code = codegen.generate(&program);
    
    // Determine output file
    let output_file = args.output.unwrap_or_else(|| {
        args.input.replace(".ki", ".cpp")
    });
    
    // Write output file
    println!("💾 Writing output: {}", output_file);
    fs::write(&output_file, &output_code)
        .map_err(|e| format!("Failed to write output file: {}", e))?;
    
    println!("✅ Compilation successful!");
    println!("📊 Statistics:");
    println!("   Input size: {} bytes", source.len());
    println!("   Output size: {} bytes", output_code.len());
    println!("   Tokens: {}", token_count);
    
    if args.optimize {
        println!("🔥 Assembly optimizations enabled");
        println!("   SIMD instructions: {}", if cpu_features.avx2 { "AVX2" } else if cpu_features.sse2 { "SSE2" } else { "None" });
    }
    
    Ok(())
}