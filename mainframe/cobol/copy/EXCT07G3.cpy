      * ==================================================================
      * COPYBOOK : EXCT07G3 - IBERIA1TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT07G3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-CREATED-TS            PIC X(26).
           05  EXCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCT-PERIL-CODE            PIC X(4).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-FILLER          PIC X(19).
