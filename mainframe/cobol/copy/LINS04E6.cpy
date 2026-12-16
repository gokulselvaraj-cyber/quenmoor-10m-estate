      * ==================================================================
      * COPYBOOK : LINS04E6 - BALTIC STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS04E6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(16).
           05  LINS-PORT-OF-DISCHARGE     PIC X(5).
           05  LINS-CREATED-TS            PIC X(26).
           05  LINS-REMARKS               PIC X(120).
           05  LINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINS-PORT-OF-LOADING       PIC X(5).
           05  LINS-COUNTRY-CODE          PIC X(2).
           05  LINS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINS-INSURED-NAME          PIC X(60).
           05  LINS-FILLER          PIC X(22).
