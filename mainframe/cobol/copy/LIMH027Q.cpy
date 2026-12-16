      * ==================================================================
      * COPYBOOK : LIMH027Q - AMER HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH027Q.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMH-EFFECTIVE-DATE        PIC 9(8).
           05  LIMH-EFFECTIVE-DATE-R REDEFINES LIMH-EFFECTIVE-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-SURVEYOR-REF          PIC X(12).
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-SETTLEMENT-DATE       PIC 9(8).
           05  LIMH-SETTLEMENT-DATE-R REDEFINES LIMH-SETTLEMENT-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-FILLER          PIC X(30).
