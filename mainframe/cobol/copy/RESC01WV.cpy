      * ==================================================================
      * COPYBOOK : RESC01WV - AMER CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC01WV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(10).
           05  RESC-CREATED-BY            PIC X(12).
           05  RESC-PRIORITY              PIC S9(9) COMP.
           05  RESC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESC-LINE-COUNT            PIC S9(9) COMP.
           05  RESC-QUANTITY              PIC S9(9) COMP.
           05  RESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESC-TREATY-REF            PIC X(12).
           05  RESC-PORT-OF-LOADING       PIC X(5).
           05  RESC-VOYAGE-REF            PIC X(16).
           05  RESC-CANCELLED-FLAG        PIC X.
           05  RESC-STATUS-CODE           PIC X(3).
           05  RESC-FILLER          PIC X(23).
