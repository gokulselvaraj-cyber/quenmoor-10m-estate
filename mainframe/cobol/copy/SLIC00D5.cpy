      * ==================================================================
      * COPYBOOK : SLIC00D5 - CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC00D5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(12).
           05  SLIC-COUNTRY-CODE          PIC X(2).
           05  SLIC-CANCELLED-FLAG        PIC X.
           05  SLIC-INSURED-NAME          PIC X(60).
           05  SLIC-CONTACT-EMAIL         PIC X(80).
           05  SLIC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIC-PERIL-CODE            PIC X(4).
           05  SLIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIC-LIEN-FLAG             PIC X.
           05  SLIC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIC-EXPIRY-DATE           PIC 9(8).
           05  SLIC-EXPIRY-DATE-R REDEFINES SLIC-EXPIRY-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-FILLER          PIC X(33).
