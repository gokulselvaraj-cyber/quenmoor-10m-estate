      * ==================================================================
      * COPYBOOK : INSS01Q3 - AMER STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS01Q3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-LINE-COUNT            PIC S9(9) COMP.
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-FILLER          PIC X(19).
