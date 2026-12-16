      * ==================================================================
      * COPYBOOK : ALLR04EA - BALTIC REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR04EA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(10).
           05  ALLR-TREATY-REF            PIC X(12).
           05  ALLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLR-LINE-COUNT            PIC S9(9) COMP.
           05  ALLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLR-PRIORITY              PIC S9(9) COMP.
           05  ALLR-EXPIRY-DATE           PIC 9(8).
           05  ALLR-EXPIRY-DATE-R REDEFINES ALLR-EXPIRY-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-EFFECTIVE-DATE        PIC 9(8).
           05  ALLR-EFFECTIVE-DATE-R REDEFINES ALLR-EFFECTIVE-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLR-PORT-OF-LOADING       PIC X(5).
           05  ALLR-INSURED-NAME          PIC X(60).
           05  ALLR-FILLER          PIC X(26).
