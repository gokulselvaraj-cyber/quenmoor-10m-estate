      * ==================================================================
      * COPYBOOK : SETR081F - GULF1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR081F.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(16).
           05  SETR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETR-PORT-OF-DISCHARGE     PIC X(5).
           05  SETR-COUNTRY-CODE          PIC X(2).
           05  SETR-CONTACT-EMAIL         PIC X(80).
           05  SETR-PRIORITY              PIC S9(9) COMP.
           05  SETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-BROKER-REF            PIC X(14).
           05  SETR-STATUS-CODE           PIC X(3).
           05  SETR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-FILLER          PIC X(19).
