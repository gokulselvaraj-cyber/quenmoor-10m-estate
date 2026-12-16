      * ==================================================================
      * COPYBOOK : SETT02FR - NORDIC TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT02FR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-CREATED-BY            PIC X(12).
           05  SETT-REMARKS               PIC X(120).
           05  SETT-PERIL-CODE            PIC X(4).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETT-VESSEL-NAME           PIC X(40).
           05  SETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-EXPIRY-DATE           PIC 9(8).
           05  SETT-EXPIRY-DATE-R REDEFINES SETT-EXPIRY-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-PRIORITY              PIC S9(9) COMP.
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-FILLER          PIC X(31).
