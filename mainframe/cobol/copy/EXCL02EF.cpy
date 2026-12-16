      * ==================================================================
      * COPYBOOK : EXCL02EF - NORDIC LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL02EF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-EXPIRY-DATE           PIC 9(8).
           05  EXCL-EXPIRY-DATE-R REDEFINES EXCL-EXPIRY-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-LINE-COUNT            PIC S9(9) COMP.
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-FILLER          PIC X(31).
