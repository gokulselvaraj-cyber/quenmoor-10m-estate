      * ==================================================================
      * COPYBOOK : VESC01MP - APAC CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC01MP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(12).
           05  VESC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESC-CANCELLED-FLAG        PIC X.
           05  VESC-PORT-OF-LOADING       PIC X(5).
           05  VESC-CREATED-TS            PIC X(26).
           05  VESC-STATUS-CODE           PIC X(3).
           05  VESC-PORT-OF-DISCHARGE     PIC X(5).
           05  VESC-CURRENCY-CODE         PIC X(3).
           05  VESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESC-FILLER          PIC X(17).
