      * ==================================================================
      * COPYBOOK : INSM04ER - BALTIC MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM04ER.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-REMARKS               PIC X(120).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(19).
