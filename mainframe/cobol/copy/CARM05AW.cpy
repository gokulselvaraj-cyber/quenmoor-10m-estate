      * ==================================================================
      * COPYBOOK : CARM05AW - EMEA1MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM05AW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARM-EFFECTIVE-DATE        PIC 9(8).
           05  CARM-EFFECTIVE-DATE-R REDEFINES CARM-EFFECTIVE-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-REMARKS               PIC X(120).
           05  CARM-PERIL-CODE            PIC X(4).
           05  CARM-QUANTITY              PIC S9(9) COMP.
           05  CARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARM-CONTACT-EMAIL         PIC X(80).
           05  CARM-VESSEL-NAME           PIC X(40).
           05  CARM-TREATY-REF            PIC X(12).
           05  CARM-CARGO-CLASS           PIC X(4).
           05  CARM-INSURED-NAME          PIC X(60).
           05  CARM-FILLER          PIC X(24).
