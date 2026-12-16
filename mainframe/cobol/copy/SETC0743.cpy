      * ==================================================================
      * COPYBOOK : SETC0743 - NORDIC1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0743.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-STATUS-CODE           PIC X(3).
           05  SETC-CREATED-TS            PIC X(26).
           05  SETC-CREATED-BY            PIC X(12).
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-BROKER-REF            PIC X(14).
           05  SETC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-PERIL-CODE            PIC X(4).
           05  SETC-EXPIRY-DATE           PIC 9(8).
           05  SETC-EXPIRY-DATE-R REDEFINES SETC-EXPIRY-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-TREATY-REF            PIC X(12).
           05  SETC-FILLER          PIC X(19).
