      * ==================================================================
      * COPYBOOK : CLAT03YI - BALTIC TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT03YI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-INSURED-NAME          PIC X(60).
           05  CLAT-CURRENCY-CODE         PIC X(3).
           05  CLAT-QUANTITY              PIC S9(9) COMP.
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-PERIL-CODE            PIC X(4).
           05  CLAT-CARGO-CLASS           PIC X(4).
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-FILLER          PIC X(34).
