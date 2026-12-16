      * ==================================================================
      * COPYBOOK : INVH010R - EMEA HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH010R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-SURVEYOR-REF          PIC X(12).
           05  INVH-VOYAGE-REF            PIC X(16).
           05  INVH-TREATY-REF            PIC X(12).
           05  INVH-PORT-OF-LOADING       PIC X(5).
           05  INVH-APPROVED-FLAG         PIC X.
           05  INVH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVH-PORT-OF-DISCHARGE     PIC X(5).
           05  INVH-CREATED-TS            PIC X(26).
           05  INVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-FILLER          PIC X(19).
