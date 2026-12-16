      * ==================================================================
      * COPYBOOK : AUDO0568 - EMEA1OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO0568.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(10).
           05  AUDO-SETTLEMENT-DATE       PIC 9(8).
           05  AUDO-SETTLEMENT-DATE-R REDEFINES AUDO-SETTLEMENT-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-UPDATED-TS            PIC X(26).
           05  AUDO-CURRENCY-CODE         PIC X(3).
           05  AUDO-COUNTRY-CODE          PIC X(2).
           05  AUDO-QUANTITY              PIC S9(9) COMP.
           05  AUDO-PORT-OF-LOADING       PIC X(5).
           05  AUDO-PRIORITY              PIC S9(9) COMP.
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDO-TREATY-REF            PIC X(12).
           05  AUDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDO-FILLER          PIC X(24).
