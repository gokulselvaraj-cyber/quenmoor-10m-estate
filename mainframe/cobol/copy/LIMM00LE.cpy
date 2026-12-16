      * ==================================================================
      * COPYBOOK : LIMM00LE - EMEA MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM00LE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-INSURED-NAME          PIC X(60).
           05  LIMM-PERIL-CODE            PIC X(4).
           05  LIMM-CARGO-CLASS           PIC X(4).
           05  LIMM-BROKER-REF            PIC X(14).
           05  LIMM-QUANTITY              PIC S9(9) COMP.
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-FILLER          PIC X(18).
