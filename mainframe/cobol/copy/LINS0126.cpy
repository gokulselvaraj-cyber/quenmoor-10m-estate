      * ==================================================================
      * COPYBOOK : LINS0126 - EMEA STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS0126.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(12).
           05  LINS-BROKER-REF            PIC X(14).
           05  LINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINS-PERIL-CODE            PIC X(4).
           05  LINS-INSURED-NAME          PIC X(60).
           05  LINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINS-EXPIRY-DATE           PIC 9(8).
           05  LINS-EXPIRY-DATE-R REDEFINES LINS-EXPIRY-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-REMARKS               PIC X(120).
           05  LINS-LINE-COUNT            PIC S9(9) COMP.
           05  LINS-FILLER          PIC X(22).
