      * ==================================================================
      * COPYBOOK : RETL02Q8 - NORDIC LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL02Q8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(12).
           05  RETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETL-PERIL-CODE            PIC X(4).
           05  RETL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETL-EXPIRY-DATE           PIC 9(8).
           05  RETL-EXPIRY-DATE-R REDEFINES RETL-EXPIRY-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-LINE-COUNT            PIC S9(9) COMP.
           05  RETL-CURRENCY-CODE         PIC X(3).
           05  RETL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETL-STATUS-CODE           PIC X(3).
           05  RETL-FILLER          PIC X(24).
