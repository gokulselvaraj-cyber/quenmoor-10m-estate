      * ==================================================================
      * COPYBOOK : CONR075M - NORDIC1REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR075M.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(10).
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-REMARKS               PIC X(120).
           05  CONR-CONTACT-EMAIL         PIC X(80).
           05  CONR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-VESSEL-NAME           PIC X(40).
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-FILLER          PIC X(26).
