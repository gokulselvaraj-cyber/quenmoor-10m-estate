      * ==================================================================
      * COPYBOOK : PERT014V - APAC TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT014V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-EXPIRY-DATE           PIC 9(8).
           05  PERT-EXPIRY-DATE-R REDEFINES PERT-EXPIRY-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-CURRENCY-CODE         PIC X(3).
           05  PERT-SURVEYOR-REF          PIC X(12).
           05  PERT-CONTACT-EMAIL         PIC X(80).
           05  PERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-QUANTITY              PIC S9(9) COMP.
           05  PERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERT-FILLER          PIC X(23).
