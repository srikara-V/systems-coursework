pub struct Emitter {
    pub code: String,
    pub header: String,
    pub full_path: String
}

impl Emitter {
    pub fn new(full_path: String) -> Self {
        Emitter {
            code: String::new(),
            header: String::new(),
            full_path
        }
    }

    pub fn emit(&mut self, code: &str) {
        self.code.push_str(code);
    }

    pub fn emit_line(&mut self, code: &str) {
        self.code.push_str(code);
        self.code.push_str("\n");
    }

    pub fn header_line(&mut self, code: &str) {
        self.header.push_str(code);
        self.header.push_str("\n");
    }

    pub fn write_to_file(&self) {
        std::fs::write(&self.full_path, format!("{}\n{}", self.header, self.code)).expect("Unable to write file");
    }
}
