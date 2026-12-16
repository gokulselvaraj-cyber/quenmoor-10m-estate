      * ==================================================================
      * COPYBOOK : CANR03GI - GULF REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR03GI.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(12).
           05  CANR-STATUS-CODE           PIC X(3).
           05  CANR-UPDATED-TS            PIC X(26).
           05  CANR-PERIL-CODE            PIC X(4).
           05  CANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANR-APPROVED-FLAG         PIC X.
           05  CANR-CONTACT-EMAIL         PIC X(80).
           05  CANR-CANCELLED-FLAG        PIC X.
           05  CANR-BROKER-REF            PIC X(14).
           05  CANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANR-PORT-OF-LOADING       PIC X(5).
           05  CANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANR-FILLER          PIC X(34).
