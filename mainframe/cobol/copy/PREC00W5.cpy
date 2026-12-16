      * ==================================================================
      * COPYBOOK : PREC00W5 - EMEA CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC00W5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(12).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREC-LIEN-FLAG             PIC X.
           05  PREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREC-REMARKS               PIC X(120).
           05  PREC-SETTLEMENT-DATE       PIC 9(8).
           05  PREC-SETTLEMENT-DATE-R REDEFINES PREC-SETTLEMENT-DATE.
               10  PREC-YYYY  PIC 9(4).
               10  PREC-MM    PIC 99.
               10  PREC-DD    PIC 99.
           05  PREC-VESSEL-NAME           PIC X(40).
           05  PREC-COUNTRY-CODE          PIC X(2).
           05  PREC-FILLER          PIC X(21).
