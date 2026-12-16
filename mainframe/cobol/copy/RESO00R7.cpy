      * ==================================================================
      * COPYBOOK : RESO00R7 - EMEA OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO00R7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(16).
           05  RESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESO-CARGO-CLASS           PIC X(4).
           05  RESO-EXPIRY-DATE           PIC 9(8).
           05  RESO-EXPIRY-DATE-R REDEFINES RESO-EXPIRY-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-CONTACT-EMAIL         PIC X(80).
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-BROKER-REF            PIC X(14).
           05  RESO-CURRENCY-CODE         PIC X(3).
           05  RESO-TREATY-REF            PIC X(12).
           05  RESO-CREATED-BY            PIC X(12).
           05  RESO-FILLER          PIC X(35).
