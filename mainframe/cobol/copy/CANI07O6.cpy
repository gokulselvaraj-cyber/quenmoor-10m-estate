      * ==================================================================
      * COPYBOOK : CANI07O6 - IBERIA1INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI07O6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(10).
           05  CANI-CANCELLED-FLAG        PIC X.
           05  CANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANI-LIEN-FLAG             PIC X.
           05  CANI-VOYAGE-REF            PIC X(16).
           05  CANI-REMARKS               PIC X(120).
           05  CANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANI-UPDATED-TS            PIC X(26).
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-FILLER          PIC X(22).
