      * ==================================================================
      * COPYBOOK : COMI05FI - EMEA1INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI05FI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-CREATED-BY            PIC X(12).
           05  COMI-CURRENCY-CODE         PIC X(3).
           05  COMI-PRIORITY              PIC S9(9) COMP.
           05  COMI-SURVEYOR-REF          PIC X(12).
           05  COMI-INSURED-NAME          PIC X(60).
           05  COMI-CARGO-CLASS           PIC X(4).
           05  COMI-CONTACT-EMAIL         PIC X(80).
           05  COMI-EFFECTIVE-DATE        PIC 9(8).
           05  COMI-EFFECTIVE-DATE-R REDEFINES COMI-EFFECTIVE-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-CANCELLED-FLAG        PIC X.
           05  COMI-REMARKS               PIC X(120).
           05  COMI-CREATED-TS            PIC X(26).
           05  COMI-FILLER          PIC X(22).
