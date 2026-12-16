      * ==================================================================
      * COPYBOOK : CLAL04OD - LEVANT LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL04OD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-QUANTITY              PIC S9(9) COMP.
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-VOYAGE-REF            PIC X(16).
           05  CLAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-CREATED-TS            PIC X(26).
           05  CLAL-FILLER          PIC X(29).
