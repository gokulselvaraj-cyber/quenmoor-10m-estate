      * ==================================================================
      * COPYBOOK : RENT05OH - APAC1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT05OH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(12).
           05  RENT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-CONTACT-EMAIL         PIC X(80).
           05  RENT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENT-UPDATED-TS            PIC X(26).
           05  RENT-CARGO-CLASS           PIC X(4).
           05  RENT-LIEN-FLAG             PIC X.
           05  RENT-APPROVED-FLAG         PIC X.
           05  RENT-INSURED-NAME          PIC X(60).
           05  RENT-VOYAGE-REF            PIC X(16).
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-CURRENCY-CODE         PIC X(3).
           05  RENT-FILLER          PIC X(33).
