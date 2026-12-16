      * ==================================================================
      * COPYBOOK : DEDC01CJ - APAC CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC01CJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(16).
           05  DEDC-QUANTITY              PIC S9(9) COMP.
           05  DEDC-LIEN-FLAG             PIC X.
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDC-COUNTRY-CODE          PIC X(2).
           05  DEDC-EFFECTIVE-DATE        PIC 9(8).
           05  DEDC-EFFECTIVE-DATE-R REDEFINES DEDC-EFFECTIVE-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-FILLER          PIC X(35).
