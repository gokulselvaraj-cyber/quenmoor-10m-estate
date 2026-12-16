      * ==================================================================
      * COPYBOOK : PAYM00GS - MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM00GS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(10).
           05  PAYM-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYM-EXPIRY-DATE           PIC 9(8).
           05  PAYM-EXPIRY-DATE-R REDEFINES PAYM-EXPIRY-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-STATUS-CODE           PIC X(3).
           05  PAYM-LINE-COUNT            PIC S9(9) COMP.
           05  PAYM-CARGO-CLASS           PIC X(4).
           05  PAYM-UPDATED-TS            PIC X(26).
           05  PAYM-FILLER          PIC X(20).
