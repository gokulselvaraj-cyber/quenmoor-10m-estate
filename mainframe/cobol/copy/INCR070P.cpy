      * ==================================================================
      * COPYBOOK : INCR070P - NORDIC1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR070P.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-LINE-COUNT            PIC S9(9) COMP.
           05  INCR-REMARKS               PIC X(120).
           05  INCR-VESSEL-NAME           PIC X(40).
           05  INCR-CANCELLED-FLAG        PIC X.
           05  INCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCR-FILLER          PIC X(17).
