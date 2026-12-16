      * ==================================================================
      * COPYBOOK : DEDM01ZV - AMER MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM01ZV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(10).
           05  DEDM-UPDATED-TS            PIC X(26).
           05  DEDM-CURRENCY-CODE         PIC X(3).
           05  DEDM-EXPIRY-DATE           PIC 9(8).
           05  DEDM-EXPIRY-DATE-R REDEFINES DEDM-EXPIRY-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-SETTLEMENT-DATE       PIC 9(8).
           05  DEDM-SETTLEMENT-DATE-R REDEFINES DEDM-SETTLEMENT-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDM-COUNTRY-CODE          PIC X(2).
           05  DEDM-VOYAGE-REF            PIC X(16).
           05  DEDM-FILLER          PIC X(35).
