      * ==================================================================
      * COPYBOOK : STAI047L - BALTIC INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI047L.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(12).
           05  STAI-BROKER-REF            PIC X(14).
           05  STAI-INSURED-NAME          PIC X(60).
           05  STAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAI-QUANTITY              PIC S9(9) COMP.
           05  STAI-UPDATED-TS            PIC X(26).
           05  STAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAI-COUNTRY-CODE          PIC X(2).
           05  STAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAI-CANCELLED-FLAG        PIC X.
           05  STAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAI-FILLER          PIC X(25).
