      * ==================================================================
      * COPYBOOK : HOLT072B - NORDIC1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT072B.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(12).
           05  HOLT-EXPIRY-DATE           PIC 9(8).
           05  HOLT-EXPIRY-DATE-R REDEFINES HOLT-EXPIRY-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLT-VESSEL-NAME           PIC X(40).
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-PERIL-CODE            PIC X(4).
           05  HOLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLT-SURVEYOR-REF          PIC X(12).
           05  HOLT-FILLER          PIC X(27).
