      * ==================================================================
      * COPYBOOK : RENC05CT - EMEA1CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC05CT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-REMARKS               PIC X(120).
           05  RENC-UPDATED-TS            PIC X(26).
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-PRIORITY              PIC S9(9) COMP.
           05  RENC-CONTACT-EMAIL         PIC X(80).
           05  RENC-EFFECTIVE-DATE        PIC 9(8).
           05  RENC-EFFECTIVE-DATE-R REDEFINES RENC-EFFECTIVE-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-STATUS-CODE           PIC X(3).
           05  RENC-CREATED-TS            PIC X(26).
           05  RENC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENC-QUANTITY              PIC S9(9) COMP.
           05  RENC-FILLER          PIC X(21).
