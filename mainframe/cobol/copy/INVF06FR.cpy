      * ==================================================================
      * COPYBOOK : INVF06FR - AMER1FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF06FR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(12).
           05  INVF-TREATY-REF            PIC X(12).
           05  INVF-PORT-OF-LOADING       PIC X(5).
           05  INVF-CREATED-TS            PIC X(26).
           05  INVF-VESSEL-NAME           PIC X(40).
           05  INVF-UPDATED-TS            PIC X(26).
           05  INVF-LIEN-FLAG             PIC X.
           05  INVF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-PORT-OF-DISCHARGE     PIC X(5).
           05  INVF-CREATED-BY            PIC X(12).
           05  INVF-FILLER          PIC X(31).
