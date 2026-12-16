      * ==================================================================
      * COPYBOOK : CONR089M - GULF1REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR089M.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-CURRENCY-CODE         PIC X(3).
           05  CONR-CANCELLED-FLAG        PIC X.
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-BROKER-REF            PIC X(14).
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-FILLER          PIC X(26).
