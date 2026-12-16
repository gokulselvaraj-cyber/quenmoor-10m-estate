      * ==================================================================
      * COPYBOOK : SETL06A3 - AMER1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL06A3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(10).
           05  SETL-PERIL-CODE            PIC X(4).
           05  SETL-EXPIRY-DATE           PIC 9(8).
           05  SETL-EXPIRY-DATE-R REDEFINES SETL-EXPIRY-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-CREATED-BY            PIC X(12).
           05  SETL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETL-STATUS-CODE           PIC X(3).
           05  SETL-COUNTRY-CODE          PIC X(2).
           05  SETL-QUANTITY              PIC S9(9) COMP.
           05  SETL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETL-FILLER          PIC X(19).
