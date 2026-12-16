      * ==================================================================
      * COPYBOOK : INCL009D - LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL009D.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-BROKER-REF            PIC X(14).
           05  INCL-CARGO-CLASS           PIC X(4).
           05  INCL-TREATY-REF            PIC X(12).
           05  INCL-SETTLEMENT-DATE       PIC 9(8).
           05  INCL-SETTLEMENT-DATE-R REDEFINES INCL-SETTLEMENT-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-EXPIRY-DATE           PIC 9(8).
           05  INCL-EXPIRY-DATE-R REDEFINES INCL-EXPIRY-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-CREATED-BY            PIC X(12).
           05  INCL-CURRENCY-CODE         PIC X(3).
           05  INCL-PRIORITY              PIC S9(9) COMP.
           05  INCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-FILLER          PIC X(17).
