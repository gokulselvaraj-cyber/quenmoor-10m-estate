      * ==================================================================
      * COPYBOOK : INCR034P - IBERIA REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR034P.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-EFFECTIVE-DATE        PIC 9(8).
           05  INCR-EFFECTIVE-DATE-R REDEFINES INCR-EFFECTIVE-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-SURVEYOR-REF          PIC X(12).
           05  INCR-COUNTRY-CODE          PIC X(2).
           05  INCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCR-FILLER          PIC X(17).
