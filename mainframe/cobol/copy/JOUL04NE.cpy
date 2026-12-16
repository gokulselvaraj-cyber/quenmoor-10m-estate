      * ==================================================================
      * COPYBOOK : JOUL04NE - LEVANT LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL04NE.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(16).
           05  JOUL-PORT-OF-LOADING       PIC X(5).
           05  JOUL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUL-QUANTITY              PIC S9(9) COMP.
           05  JOUL-REMARKS               PIC X(120).
           05  JOUL-CREATED-TS            PIC X(26).
           05  JOUL-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUL-FILLER          PIC X(18).
