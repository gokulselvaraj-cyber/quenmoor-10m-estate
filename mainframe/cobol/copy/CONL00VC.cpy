      * ==================================================================
      * COPYBOOK : CONL00VC - EMEA LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL00VC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-CREATED-TS            PIC X(26).
           05  CONL-COUNTRY-CODE          PIC X(2).
           05  CONL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONL-APPROVED-FLAG         PIC X.
           05  CONL-TREATY-REF            PIC X(12).
           05  CONL-VESSEL-NAME           PIC X(40).
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-LINE-COUNT            PIC S9(9) COMP.
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-FILLER          PIC X(16).
