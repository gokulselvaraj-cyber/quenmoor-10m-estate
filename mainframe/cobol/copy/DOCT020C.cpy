      * ==================================================================
      * COPYBOOK : DOCT020C - AMER TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT020C.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(10).
           05  DOCT-PORT-OF-LOADING       PIC X(5).
           05  DOCT-UPDATED-TS            PIC X(26).
           05  DOCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-COUNTRY-CODE          PIC X(2).
           05  DOCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCT-VESSEL-NAME           PIC X(40).
           05  DOCT-LINE-COUNT            PIC S9(9) COMP.
           05  DOCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCT-CREATED-BY            PIC X(12).
           05  DOCT-APPROVED-FLAG         PIC X.
           05  DOCT-FILLER          PIC X(28).
