      * ==================================================================
      * COPYBOOK : LIMM02TE - IBERIA MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM02TE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(16).
           05  LIMM-CARGO-CLASS           PIC X(4).
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMM-SETTLEMENT-DATE       PIC 9(8).
           05  LIMM-SETTLEMENT-DATE-R REDEFINES LIMM-SETTLEMENT-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-EXPIRY-DATE           PIC 9(8).
           05  LIMM-EXPIRY-DATE-R REDEFINES LIMM-EXPIRY-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-CREATED-BY            PIC X(12).
           05  LIMM-CREATED-TS            PIC X(26).
           05  LIMM-BROKER-REF            PIC X(14).
           05  LIMM-STATUS-CODE           PIC X(3).
           05  LIMM-VOYAGE-REF            PIC X(16).
           05  LIMM-FILLER          PIC X(18).
