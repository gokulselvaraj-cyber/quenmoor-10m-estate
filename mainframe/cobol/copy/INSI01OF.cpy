      * ==================================================================
      * COPYBOOK : INSI01OF - AMER INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI01OF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-FILLER          PIC X(31).
