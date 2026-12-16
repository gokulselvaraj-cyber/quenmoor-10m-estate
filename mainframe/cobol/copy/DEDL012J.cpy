      * ==================================================================
      * COPYBOOK : DEDL012J - EMEA LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL012J.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(12).
           05  DEDL-REMARKS               PIC X(120).
           05  DEDL-EXPIRY-DATE           PIC 9(8).
           05  DEDL-EXPIRY-DATE-R REDEFINES DEDL-EXPIRY-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-PRIORITY              PIC S9(9) COMP.
           05  DEDL-QUANTITY              PIC S9(9) COMP.
           05  DEDL-VOYAGE-REF            PIC X(16).
           05  DEDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDL-COUNTRY-CODE          PIC X(2).
           05  DEDL-CURRENCY-CODE         PIC X(3).
           05  DEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDL-FILLER          PIC X(35).
