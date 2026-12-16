      * ==================================================================
      * COPYBOOK : PAYC04TG - LEVANT CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC04TG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYC-REMARKS               PIC X(120).
           05  PAYC-EFFECTIVE-DATE        PIC 9(8).
           05  PAYC-EFFECTIVE-DATE-R REDEFINES PAYC-EFFECTIVE-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-VOYAGE-REF            PIC X(16).
           05  PAYC-APPROVED-FLAG         PIC X.
           05  PAYC-COUNTRY-CODE          PIC X(2).
           05  PAYC-LINE-COUNT            PIC S9(9) COMP.
           05  PAYC-CONTACT-EMAIL         PIC X(80).
           05  PAYC-CANCELLED-FLAG        PIC X.
           05  PAYC-FILLER          PIC X(20).
