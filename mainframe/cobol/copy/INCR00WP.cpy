      * ==================================================================
      * COPYBOOK : INCR00WP - EMEA REINSURANCE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCR00WP.
           05  INCR-REC-TYPE        PIC X(2).
           05  INCR-INCIDENT-NO           PIC X(12).
           05  INCR-REINSURANCE-REF       PIC X(12).
           05  INCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCR-STATUS-CODE           PIC X(3).
           05  INCR-COUNTRY-CODE          PIC X(2).
           05  INCR-CANCELLED-FLAG        PIC X.
           05  INCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCR-BROKER-REF            PIC X(14).
           05  INCR-LIEN-FLAG             PIC X.
           05  INCR-REMARKS               PIC X(120).
           05  INCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCR-FILLER          PIC X(17).
