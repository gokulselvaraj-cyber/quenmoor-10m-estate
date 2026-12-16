      * ==================================================================
      * COPYBOOK : CLAM029P - NORDIC MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM029P.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-EXPIRY-DATE           PIC 9(8).
           05  CLAM-EXPIRY-DATE-R REDEFINES CLAM-EXPIRY-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-UPDATED-TS            PIC X(26).
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(29).
