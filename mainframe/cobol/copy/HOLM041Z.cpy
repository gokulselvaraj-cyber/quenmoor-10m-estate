      * ==================================================================
      * COPYBOOK : HOLM041Z - BALTIC MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM041Z.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(16).
           05  HOLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLM-LINE-COUNT            PIC S9(9) COMP.
           05  HOLM-SURVEYOR-REF          PIC X(12).
           05  HOLM-CARGO-CLASS           PIC X(4).
           05  HOLM-COUNTRY-CODE          PIC X(2).
           05  HOLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLM-CANCELLED-FLAG        PIC X.
           05  HOLM-CURRENCY-CODE         PIC X(3).
           05  HOLM-REMARKS               PIC X(120).
           05  HOLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLM-FILLER          PIC X(39).
