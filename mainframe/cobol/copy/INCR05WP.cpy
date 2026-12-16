      * ==================================================================
      * COPYBOOK : INCR05WP - APAC1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR05WP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-CURRENCY-CODE         PIC X(3).
           05  INCR-STATUS-CODE           PIC X(3).
           05  INCR-VESSEL-NAME           PIC X(40).
           05  INCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-VOYAGE-REF            PIC X(16).
           05  INCR-CREATED-BY            PIC X(12).
           05  INCR-SETTLEMENT-DATE       PIC 9(8).
           05  INCR-SETTLEMENT-DATE-R REDEFINES INCR-SETTLEMENT-DATE.
               10  INCR-YYYY  PIC 9(4).
               10  INCR-MM    PIC 99.
               10  INCR-DD    PIC 99.
           05  INCR-FILLER          PIC X(17).
