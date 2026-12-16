      * ==================================================================
      * COPYBOOK : MANM055B - EMEA1MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM055B.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(16).
           05  MANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANM-PERIL-CODE            PIC X(4).
           05  MANM-REMARKS               PIC X(120).
           05  MANM-SETTLEMENT-DATE       PIC 9(8).
           05  MANM-SETTLEMENT-DATE-R REDEFINES MANM-SETTLEMENT-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-EXPIRY-DATE           PIC 9(8).
           05  MANM-EXPIRY-DATE-R REDEFINES MANM-EXPIRY-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-VESSEL-NAME           PIC X(40).
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-LINE-COUNT            PIC S9(9) COMP.
           05  MANM-UPDATED-TS            PIC X(26).
           05  MANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANM-FILLER          PIC X(39).
