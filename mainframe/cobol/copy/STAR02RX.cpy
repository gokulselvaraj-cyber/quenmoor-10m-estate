      * ==================================================================
      * COPYBOOK : STAR02RX - NORDIC REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR02RX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(12).
           05  STAR-PERIL-CODE            PIC X(4).
           05  STAR-CREATED-BY            PIC X(12).
           05  STAR-QUANTITY              PIC S9(9) COMP.
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-CANCELLED-FLAG        PIC X.
           05  STAR-CONTACT-EMAIL         PIC X(80).
           05  STAR-PORT-OF-DISCHARGE     PIC X(5).
           05  STAR-APPROVED-FLAG         PIC X.
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
