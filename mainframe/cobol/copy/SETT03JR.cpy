      * ==================================================================
      * COPYBOOK : SETT03JR - GULF TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT03JR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(12).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-APPROVED-FLAG         PIC X.
           05  SETT-STATUS-CODE           PIC X(3).
           05  SETT-PERIL-CODE            PIC X(4).
           05  SETT-EXPIRY-DATE           PIC 9(8).
           05  SETT-EXPIRY-DATE-R REDEFINES SETT-EXPIRY-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETT-UPDATED-TS            PIC X(26).
           05  SETT-CURRENCY-CODE         PIC X(3).
           05  SETT-PRIORITY              PIC S9(9) COMP.
           05  SETT-VESSEL-NAME           PIC X(40).
           05  SETT-BROKER-REF            PIC X(14).
           05  SETT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETT-FILLER          PIC X(31).
