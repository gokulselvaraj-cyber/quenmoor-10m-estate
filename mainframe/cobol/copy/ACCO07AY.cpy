      * ==================================================================
      * COPYBOOK : ACCO07AY - IBERIA1OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO07AY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(10).
           05  ACCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCO-VOYAGE-REF            PIC X(16).
           05  ACCO-EXPIRY-DATE           PIC 9(8).
           05  ACCO-EXPIRY-DATE-R REDEFINES ACCO-EXPIRY-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCO-COUNTRY-CODE          PIC X(2).
           05  ACCO-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-TREATY-REF            PIC X(12).
           05  ACCO-PERIL-CODE            PIC X(4).
           05  ACCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCO-PRIORITY              PIC S9(9) COMP.
           05  ACCO-FILLER          PIC X(26).
