      * ==================================================================
      * COPYBOOK : ADJR01Z2 - AMER REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR01Z2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(12).
           05  ADJR-VOYAGE-REF            PIC X(16).
           05  ADJR-BROKER-REF            PIC X(14).
           05  ADJR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-PORT-OF-LOADING       PIC X(5).
           05  ADJR-TREATY-REF            PIC X(12).
           05  ADJR-UPDATED-TS            PIC X(26).
           05  ADJR-LIEN-FLAG             PIC X.
           05  ADJR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-FILLER          PIC X(30).
