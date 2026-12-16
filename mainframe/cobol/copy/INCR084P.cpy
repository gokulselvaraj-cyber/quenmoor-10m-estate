      * ==================================================================
      * COPYBOOK : INCR084P - GULF1REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR084P.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-CONTACT-EMAIL         PIC X(80).
           05  INCR-UPDATED-TS            PIC X(26).
           05  INCR-COUNTRY-CODE          PIC X(2).
           05  INCR-PORT-OF-LOADING       PIC X(5).
           05  INCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-PRIORITY              PIC S9(9) COMP.
           05  INCR-QUANTITY              PIC S9(9) COMP.
           05  INCR-LIEN-FLAG             PIC X.
           05  INCR-FILLER          PIC X(17).
