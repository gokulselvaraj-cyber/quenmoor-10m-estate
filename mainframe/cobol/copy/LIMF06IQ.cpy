      * ==================================================================
      * COPYBOOK : LIMF06IQ - AMER1FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF06IQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(12).
           05  LIMF-VOYAGE-REF            PIC X(16).
           05  LIMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMF-CARGO-CLASS           PIC X(4).
           05  LIMF-PORT-OF-LOADING       PIC X(5).
           05  LIMF-LINE-COUNT            PIC S9(9) COMP.
           05  LIMF-VESSEL-NAME           PIC X(40).
           05  LIMF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMF-PERIL-CODE            PIC X(4).
           05  LIMF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMF-CANCELLED-FLAG        PIC X.
           05  LIMF-EXPIRY-DATE           PIC 9(8).
           05  LIMF-EXPIRY-DATE-R REDEFINES LIMF-EXPIRY-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-FILLER          PIC X(18).
