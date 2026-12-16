      * ==================================================================
      * COPYBOOK : SETH025R - AMER HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH025R.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-SURVEYOR-REF          PIC X(12).
           05  SETH-CREATED-TS            PIC X(26).
           05  SETH-PRIORITY              PIC S9(9) COMP.
           05  SETH-STATUS-CODE           PIC X(3).
           05  SETH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETH-CARGO-CLASS           PIC X(4).
           05  SETH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETH-FILLER          PIC X(31).
