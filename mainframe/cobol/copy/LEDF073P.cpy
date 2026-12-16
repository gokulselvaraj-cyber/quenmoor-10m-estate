      * ==================================================================
      * COPYBOOK : LEDF073P - NORDIC1FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF073P.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(10).
           05  LEDF-CREATED-BY            PIC X(12).
           05  LEDF-UPDATED-TS            PIC X(26).
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-QUANTITY              PIC S9(9) COMP.
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDF-PORT-OF-LOADING       PIC X(5).
           05  LEDF-TREATY-REF            PIC X(12).
           05  LEDF-STATUS-CODE           PIC X(3).
           05  LEDF-CANCELLED-FLAG        PIC X.
           05  LEDF-FILLER          PIC X(29).
