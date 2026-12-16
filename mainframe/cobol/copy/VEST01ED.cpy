      * ==================================================================
      * COPYBOOK : VEST01ED - APAC TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST01ED.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(10).
           05  VEST-BROKER-REF            PIC X(14).
           05  VEST-PRIORITY              PIC S9(9) COMP.
           05  VEST-CARGO-CLASS           PIC X(4).
           05  VEST-CANCELLED-FLAG        PIC X.
           05  VEST-UPDATED-TS            PIC X(26).
           05  VEST-EXPIRY-DATE           PIC 9(8).
           05  VEST-EXPIRY-DATE-R REDEFINES VEST-EXPIRY-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VEST-CONTACT-EMAIL         PIC X(80).
           05  VEST-FILLER          PIC X(29).
