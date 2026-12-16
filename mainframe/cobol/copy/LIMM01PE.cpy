      * ==================================================================
      * COPYBOOK : LIMM01PE - AMER MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM01PE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(16).
           05  LIMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMM-QUANTITY              PIC S9(9) COMP.
           05  LIMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMM-LINE-COUNT            PIC S9(9) COMP.
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-PRIORITY              PIC S9(9) COMP.
           05  LIMM-CARGO-CLASS           PIC X(4).
           05  LIMM-UPDATED-TS            PIC X(26).
           05  LIMM-INSURED-NAME          PIC X(60).
           05  LIMM-CONTACT-EMAIL         PIC X(80).
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-FILLER          PIC X(18).
