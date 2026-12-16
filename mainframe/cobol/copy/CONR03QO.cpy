      * ==================================================================
      * COPYBOOK : CONR03QO - GULF REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR03QO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(10).
           05  CONR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONR-CONTACT-EMAIL         PIC X(80).
           05  CONR-PERIL-CODE            PIC X(4).
           05  CONR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONR-LINE-COUNT            PIC S9(9) COMP.
           05  CONR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-FILLER          PIC X(16).
