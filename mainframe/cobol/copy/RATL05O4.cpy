      * ==================================================================
      * COPYBOOK : RATL05O4 - APAC1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL05O4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-QUANTITY              PIC S9(9) COMP.
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-COUNTRY-CODE          PIC X(2).
           05  RATL-CURRENCY-CODE         PIC X(3).
           05  RATL-TREATY-REF            PIC X(12).
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-CONTACT-EMAIL         PIC X(80).
           05  RATL-CARGO-CLASS           PIC X(4).
           05  RATL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
