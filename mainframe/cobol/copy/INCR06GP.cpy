      * ==================================================================
      * COPYBOOK : INCR06GP - AMER1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR06GP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(16).
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-EXPIRY-DATE           PIC 9(8).
           05  INCR-EXPIRY-DATE-R REDEFINES INCR-EXPIRY-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-CANCELLED-FLAG        PIC X.
           05  INCR-VESSEL-NAME           PIC X(40).
           05  INCR-CONTACT-EMAIL         PIC X(80).
           05  INCR-LINE-COUNT            PIC S9(9) COMP.
           05  INCR-CARGO-CLASS           PIC X(4).
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-COUNTRY-CODE          PIC X(2).
           05  INCR-FILLER          PIC X(17).
