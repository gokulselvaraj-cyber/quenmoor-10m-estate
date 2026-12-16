      * ==================================================================
      * COPYBOOK : DEDB02VJ - IBERIA BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB02VJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(10).
           05  DEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-STATUS-CODE           PIC X(3).
           05  DEDB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDB-TREATY-REF            PIC X(12).
           05  DEDB-PORT-OF-LOADING       PIC X(5).
           05  DEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDB-QUANTITY              PIC S9(9) COMP.
           05  DEDB-CREATED-TS            PIC X(26).
           05  DEDB-FILLER          PIC X(23).
