      * ==================================================================
      * COPYBOOK : SETR06XF - NORDIC1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR06XF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-PORT-OF-DISCHARGE     PIC X(5).
           05  SETR-BROKER-REF            PIC X(14).
           05  SETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETR-QUANTITY              PIC S9(9) COMP.
           05  SETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-PORT-OF-LOADING       PIC X(5).
           05  SETR-FILLER          PIC X(19).
