      * ==================================================================
      * COPYBOOK : COMO01WU - AMER OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO01WU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(16).
           05  COMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMO-QUANTITY              PIC S9(9) COMP.
           05  COMO-UPDATED-TS            PIC X(26).
           05  COMO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-SURVEYOR-REF          PIC X(12).
           05  COMO-CREATED-BY            PIC X(12).
           05  COMO-SETTLEMENT-DATE       PIC 9(8).
           05  COMO-SETTLEMENT-DATE-R REDEFINES COMO-SETTLEMENT-DATE.
               10  COMO-YYYY  PIC 9(4).
               10  COMO-MM    PIC 99.
               10  COMO-DD    PIC 99.
           05  COMO-CREATED-TS            PIC X(26).
           05  COMO-COUNTRY-CODE          PIC X(2).
           05  COMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMO-FILLER          PIC X(22).
