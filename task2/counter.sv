
module counter #(
    parameter WIDTH = 8
)(
    // interface signals
    input  logic             clk,    // clock
    input  logic             rst,    // reset
    input  logic             en,     // counter enable
    output logic [WIDTH-1:0] count   // count output
);

always_ff @ (posedge clk or posedge rst)
    if (rst) count <= {WIDTH{1'b0}}; // <= 8'b0 or <= '0
    else if (en)  count <= count + 8'd1;
    else     count <= count - {{WIDTH-1{1'b0}}, 1'd1};

endmodule
