      * ==================================================================
      * COPYBOOK : CARL06LK - AMER1LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL06LK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(10).
           05  CARL-VOYAGE-REF            PIC X(16).
           05  CARL-REMARKS               PIC X(120).
           05  CARL-CREATED-TS            PIC X(26).
           05  CARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-EXPIRY-DATE           PIC 9(8).
           05  CARL-EXPIRY-DATE-R REDEFINES CARL-EXPIRY-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARL-COUNTRY-CODE          PIC X(2).
           05  CARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARL-INSURED-NAME          PIC X(60).
           05  CARL-FILLER          PIC X(24).
