      * ==================================================================
      * COPYBOOK : CANR02WI - IBERIA REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR02WI.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(10).
           05  CANR-UPDATED-TS            PIC X(26).
           05  CANR-LIEN-FLAG             PIC X.
           05  CANR-PRIORITY              PIC S9(9) COMP.
           05  CANR-LINE-COUNT            PIC S9(9) COMP.
           05  CANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANR-CREATED-TS            PIC X(26).
           05  CANR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANR-PORT-OF-DISCHARGE     PIC X(5).
           05  CANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANR-PERIL-CODE            PIC X(4).
           05  CANR-FILLER          PIC X(34).
