      * ==================================================================
      * COPYBOOK : PREC05W5 - APAC1CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC05W5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(12).
           05  PREC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREC-EFFECTIVE-DATE        PIC 9(8).
           05  PREC-EFFECTIVE-DATE-R REDEFINES PREC-EFFECTIVE-DATE.
               10  PREC-YYYY  PIC 9(4).
               10  PREC-MM    PIC 99.
               10  PREC-DD    PIC 99.
           05  PREC-TREATY-REF            PIC X(12).
           05  PREC-CREATED-BY            PIC X(12).
           05  PREC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREC-CARGO-CLASS           PIC X(4).
           05  PREC-REMARKS               PIC X(120).
           05  PREC-FILLER          PIC X(21).
