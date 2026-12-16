      * ==================================================================
      * COPYBOOK : LINS06M6 - AMER1STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS06M6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(10).
           05  LINS-CANCELLED-FLAG        PIC X.
           05  LINS-CURRENCY-CODE         PIC X(3).
           05  LINS-PORT-OF-DISCHARGE     PIC X(5).
           05  LINS-CARGO-CLASS           PIC X(4).
           05  LINS-PERIL-CODE            PIC X(4).
           05  LINS-INSURED-NAME          PIC X(60).
           05  LINS-CREATED-TS            PIC X(26).
           05  LINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINS-CONTACT-EMAIL         PIC X(80).
           05  LINS-LIEN-FLAG             PIC X.
           05  LINS-FILLER          PIC X(22).
