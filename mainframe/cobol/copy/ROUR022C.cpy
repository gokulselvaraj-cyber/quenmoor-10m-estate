      * ==================================================================
      * COPYBOOK : ROUR022C - AMER REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR022C.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(10).
           05  ROUR-APPROVED-FLAG         PIC X.
           05  ROUR-VESSEL-NAME           PIC X(40).
           05  ROUR-PRIORITY              PIC S9(9) COMP.
           05  ROUR-CANCELLED-FLAG        PIC X.
           05  ROUR-PORT-OF-LOADING       PIC X(5).
           05  ROUR-LINE-COUNT            PIC S9(9) COMP.
           05  ROUR-SURVEYOR-REF          PIC X(12).
           05  ROUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUR-EFFECTIVE-DATE        PIC 9(8).
           05  ROUR-EFFECTIVE-DATE-R REDEFINES ROUR-EFFECTIVE-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-EXPIRY-DATE           PIC 9(8).
           05  ROUR-EXPIRY-DATE-R REDEFINES ROUR-EXPIRY-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-CREATED-BY            PIC X(12).
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-FILLER          PIC X(28).
