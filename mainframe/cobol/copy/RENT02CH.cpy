      * ==================================================================
      * COPYBOOK : RENT02CH - NORDIC TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT02CH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(16).
           05  RENT-LIEN-FLAG             PIC X.
           05  RENT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENT-CARGO-CLASS           PIC X(4).
           05  RENT-APPROVED-FLAG         PIC X.
           05  RENT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-CREATED-TS            PIC X(26).
           05  RENT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENT-COUNTRY-CODE          PIC X(2).
           05  RENT-EFFECTIVE-DATE        PIC 9(8).
           05  RENT-EFFECTIVE-DATE-R REDEFINES RENT-EFFECTIVE-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-CREATED-BY            PIC X(12).
           05  RENT-SURVEYOR-REF          PIC X(12).
           05  RENT-FILLER          PIC X(33).
