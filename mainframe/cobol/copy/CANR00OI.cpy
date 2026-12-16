      * ==================================================================
      * COPYBOOK : CANR00OI - EMEA REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR00OI.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(12).
           05  CANR-SETTLEMENT-DATE       PIC 9(8).
           05  CANR-SETTLEMENT-DATE-R REDEFINES CANR-SETTLEMENT-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANR-VOYAGE-REF            PIC X(16).
           05  CANR-LINE-COUNT            PIC S9(9) COMP.
           05  CANR-REMARKS               PIC X(120).
           05  CANR-QUANTITY              PIC S9(9) COMP.
           05  CANR-EFFECTIVE-DATE        PIC 9(8).
           05  CANR-EFFECTIVE-DATE-R REDEFINES CANR-EFFECTIVE-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-BROKER-REF            PIC X(14).
           05  CANR-CANCELLED-FLAG        PIC X.
           05  CANR-EXPIRY-DATE           PIC 9(8).
           05  CANR-EXPIRY-DATE-R REDEFINES CANR-EXPIRY-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANR-CARGO-CLASS           PIC X(4).
           05  CANR-FILLER          PIC X(34).
