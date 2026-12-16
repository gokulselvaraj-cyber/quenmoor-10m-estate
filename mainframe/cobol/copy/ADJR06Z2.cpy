      * ==================================================================
      * COPYBOOK : ADJR06Z2 - NORDIC1REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR06Z2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(16).
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJR-CREATED-BY            PIC X(12).
           05  ADJR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJR-LIEN-FLAG             PIC X.
           05  ADJR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJR-PRIORITY              PIC S9(9) COMP.
           05  ADJR-FILLER          PIC X(30).
