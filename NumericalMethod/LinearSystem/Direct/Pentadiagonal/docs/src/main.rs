use komainu::{Document, Expr};

fn define_element(doc: &mut Document, name: &str, symbol: &str) {
    let symbol = doc.symbol(&format!("{}_symbol", name), symbol);
    doc.operator(name, 1, {
        let symbol = symbol.clone();
        move |args| Expr::subscript(&symbol, &args[0])
    });
}

fn main() -> Result<(), Box<dyn std::error::Error>> {
    let template = std::fs::read_to_string("template/README.komainu.md")?;
    let mut doc = Document::new(template);
    doc.symbol("dof", "N");
    doc.symbol("index", "i");
    doc.operator("fraction", 2, |args| Expr::fraction(&args[0], &args[1]));
    define_element(&mut doc, "outer_lower_diagonal", r"\lambda");
    define_element(&mut doc, "inner_lower_diagonal", "l");
    define_element(&mut doc, "main_diagonal", "m");
    define_element(&mut doc, "inner_upper_diagonal", "u");
    define_element(&mut doc, "outer_upper_diagonal", r"\upsilon");
    define_element(&mut doc, "inout", "q");
    let updated_symbol = doc.symbol("updated_symbol", r"\prime");
    doc.operator("updated", 1, {
        let updated_symbol = updated_symbol.clone();
        move |args| Expr::superscript(&args[0], &updated_symbol)
    });
    let final_symbol = doc.symbol("final_symbol", r"\prime\prime");
    doc.operator("final", 1, {
        let final_symbol = final_symbol.clone();
        move |args| Expr::superscript(&args[0], &final_symbol)
    });
    let markdown = doc.render()?;
    std::fs::write("output/README.md", markdown)?;
    Ok(())
}
