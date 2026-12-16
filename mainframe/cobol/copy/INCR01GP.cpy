      * ==================================================================
      * COPYBOOK : INCR01GP - APAC REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR01GP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(10).
           05  INCR-SETTLEMENT-DATE       PIC 9(8).
           05  INCR-SETTLEMENT-DATE-R REDEFINES INCR-SETTLEMENT-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-CREATED-BY            PIC X(12).
           05  INCR-CONTACT-EMAIL         PIC X(80).
           05  INCR-PORT-OF-DISCHARGE     PIC X(5).
           05  INCR-EFFECTIVE-DATE        PIC 9(8).
           05  INCR-EFFECTIVE-DATE-R REDEFINES INCR-EFFECTIVE-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-CARGO-CLASS           PIC X(4).
           05  INCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCR-FILLER          PIC X(17).
