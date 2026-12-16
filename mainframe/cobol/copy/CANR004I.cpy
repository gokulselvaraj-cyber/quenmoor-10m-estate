      * ==================================================================
      * COPYBOOK : CANR004I - REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR004I.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(16).
           05  CANR-CREATED-BY            PIC X(12).
           05  CANR-CONTACT-EMAIL         PIC X(80).
           05  CANR-UPDATED-TS            PIC X(26).
           05  CANR-STATUS-CODE           PIC X(3).
           05  CANR-QUANTITY              PIC S9(9) COMP.
           05  CANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANR-CURRENCY-CODE         PIC X(3).
           05  CANR-PORT-OF-LOADING       PIC X(5).
           05  CANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANR-SURVEYOR-REF          PIC X(12).
           05  CANR-APPROVED-FLAG         PIC X.
           05  CANR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANR-FILLER          PIC X(34).
