      * ==================================================================
      * COPYBOOK : SETH05HR - EMEA1HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH05HR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(12).
           05  SETH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETH-STATUS-CODE           PIC X(3).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETH-CARGO-CLASS           PIC X(4).
           05  SETH-PERIL-CODE            PIC X(4).
           05  SETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETH-LINE-COUNT            PIC S9(9) COMP.
           05  SETH-QUANTITY              PIC S9(9) COMP.
           05  SETH-FILLER          PIC X(31).
