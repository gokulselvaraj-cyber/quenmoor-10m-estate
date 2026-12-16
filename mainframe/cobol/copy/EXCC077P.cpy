      * ==================================================================
      * COPYBOOK : EXCC077P - NORDIC1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC077P.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(12).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-EXPIRY-DATE           PIC 9(8).
           05  EXCC-EXPIRY-DATE-R REDEFINES EXCC-EXPIRY-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-CURRENCY-CODE         PIC X(3).
           05  EXCC-CANCELLED-FLAG        PIC X.
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-CREATED-BY            PIC X(12).
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-FILLER          PIC X(29).
