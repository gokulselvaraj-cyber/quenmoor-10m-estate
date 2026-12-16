      * ==================================================================
      * COPYBOOK : CESS05GJ - EMEA1STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS05GJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(10).
           05  CESS-CARGO-CLASS           PIC X(4).
           05  CESS-CANCELLED-FLAG        PIC X.
           05  CESS-BROKER-REF            PIC X(14).
           05  CESS-EXPIRY-DATE           PIC 9(8).
           05  CESS-EXPIRY-DATE-R REDEFINES CESS-EXPIRY-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-QUANTITY              PIC S9(9) COMP.
           05  CESS-TREATY-REF            PIC X(12).
           05  CESS-EFFECTIVE-DATE        PIC 9(8).
           05  CESS-EFFECTIVE-DATE-R REDEFINES CESS-EFFECTIVE-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-APPROVED-FLAG         PIC X.
           05  CESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-CURRENCY-CODE         PIC X(3).
           05  CESS-FILLER          PIC X(35).
