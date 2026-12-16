      * ==================================================================
      * COPYBOOK : BORI07I9 - IBERIA1INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI07I9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-APPROVED-FLAG         PIC X.
           05  BORI-PORT-OF-LOADING       PIC X(5).
           05  BORI-CONTACT-EMAIL         PIC X(80).
           05  BORI-SETTLEMENT-DATE       PIC 9(8).
           05  BORI-SETTLEMENT-DATE-R REDEFINES BORI-SETTLEMENT-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-COUNTRY-CODE          PIC X(2).
           05  BORI-PERIL-CODE            PIC X(4).
           05  BORI-CANCELLED-FLAG        PIC X.
           05  BORI-QUANTITY              PIC S9(9) COMP.
           05  BORI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORI-LINE-COUNT            PIC S9(9) COMP.
           05  BORI-FILLER          PIC X(25).
