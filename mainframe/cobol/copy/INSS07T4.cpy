      * ==================================================================
      * COPYBOOK : INSS07T4 - GULF1STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS07T4.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(32).
