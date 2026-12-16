      * ==================================================================
      * COPYBOOK : INSF078M - IBERIA1FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF078M.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-UPDATED-TS            PIC X(26).
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-TREATY-REF            PIC X(12).
           05  INSF-FILLER          PIC X(38).
