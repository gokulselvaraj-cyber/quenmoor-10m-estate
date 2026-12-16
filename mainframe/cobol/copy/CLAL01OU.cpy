      * ==================================================================
      * COPYBOOK : CLAL01OU - AMER LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL01OU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-BROKER-REF            PIC X(14).
           05  CLAL-QUANTITY              PIC S9(9) COMP.
           05  CLAL-VESSEL-NAME           PIC X(40).
           05  CLAL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-UPDATED-TS            PIC X(26).
           05  CLAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-FILLER          PIC X(22).
