      * ==================================================================
      * COPYBOOK : INSL021Y - AMER LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL021Y.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-FILLER          PIC X(38).
