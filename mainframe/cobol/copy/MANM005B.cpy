      * ==================================================================
      * COPYBOOK : MANM005B - MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM005B.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(12).
           05  MANM-SETTLEMENT-DATE       PIC 9(8).
           05  MANM-SETTLEMENT-DATE-R REDEFINES MANM-SETTLEMENT-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-REMARKS               PIC X(120).
           05  MANM-BROKER-REF            PIC X(14).
           05  MANM-CARGO-CLASS           PIC X(4).
           05  MANM-LIEN-FLAG             PIC X.
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANM-PORT-OF-DISCHARGE     PIC X(5).
           05  MANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANM-FILLER          PIC X(39).
