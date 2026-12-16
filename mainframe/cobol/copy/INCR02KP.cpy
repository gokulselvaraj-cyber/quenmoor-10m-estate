      * ==================================================================
      * COPYBOOK : INCR02KP - NORDIC REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR02KP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(10).
           05  INCR-EXPIRY-DATE           PIC 9(8).
           05  INCR-EXPIRY-DATE-R REDEFINES INCR-EXPIRY-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-PORT-OF-LOADING       PIC X(5).
           05  INCR-CANCELLED-FLAG        PIC X.
           05  INCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-CARGO-CLASS           PIC X(4).
           05  INCR-CREATED-TS            PIC X(26).
           05  INCR-REMARKS               PIC X(120).
           05  INCR-VESSEL-NAME           PIC X(40).
           05  INCR-FILLER          PIC X(17).
