      * ==================================================================
      * COPYBOOK : PERP00HJ - PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP00HJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(12).
           05  PERP-SETTLEMENT-DATE       PIC 9(8).
           05  PERP-SETTLEMENT-DATE-R REDEFINES PERP-SETTLEMENT-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERP-VESSEL-NAME           PIC X(40).
           05  PERP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERP-CREATED-TS            PIC X(26).
           05  PERP-CONTACT-EMAIL         PIC X(80).
           05  PERP-PORT-OF-LOADING       PIC X(5).
           05  PERP-INSURED-NAME          PIC X(60).
           05  PERP-FILLER          PIC X(23).
