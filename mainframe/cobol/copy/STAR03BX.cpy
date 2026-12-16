      * ==================================================================
      * COPYBOOK : STAR03BX - IBERIA REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR03BX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(12).
           05  STAR-TREATY-REF            PIC X(12).
           05  STAR-BROKER-REF            PIC X(14).
           05  STAR-CREATED-TS            PIC X(26).
           05  STAR-CREATED-BY            PIC X(12).
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-CURRENCY-CODE         PIC X(3).
           05  STAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAR-CONTACT-EMAIL         PIC X(80).
           05  STAR-FILLER          PIC X(37).
