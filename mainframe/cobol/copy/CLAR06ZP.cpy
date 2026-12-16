      * ==================================================================
      * COPYBOOK : CLAR06ZP - NORDIC1REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR06ZP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-CANCELLED-FLAG        PIC X.
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-COUNTRY-CODE          PIC X(2).
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-FILLER          PIC X(29).
