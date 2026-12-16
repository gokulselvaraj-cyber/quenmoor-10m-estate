      * ==================================================================
      * COPYBOOK : INSF0203 - AMER FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0203.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-SETTLEMENT-DATE       PIC 9(8).
           05  INSF-SETTLEMENT-DATE-R REDEFINES INSF-SETTLEMENT-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-EFFECTIVE-DATE        PIC 9(8).
           05  INSF-EFFECTIVE-DATE-R REDEFINES INSF-EFFECTIVE-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-PERIL-CODE            PIC X(4).
           05  INSF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(19).
