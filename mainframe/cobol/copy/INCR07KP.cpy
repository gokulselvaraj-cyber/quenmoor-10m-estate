      * ==================================================================
      * COPYBOOK : INCR07KP - IBERIA1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR07KP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-EXPIRY-DATE           PIC 9(8).
           05  INCR-EXPIRY-DATE-R REDEFINES INCR-EXPIRY-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-PORT-OF-LOADING       PIC X(5).
           05  INCR-SURVEYOR-REF          PIC X(12).
           05  INCR-INSURED-NAME          PIC X(60).
           05  INCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-COUNTRY-CODE          PIC X(2).
           05  INCR-CREATED-TS            PIC X(26).
           05  INCR-FILLER          PIC X(17).
