      * ==================================================================
      * COPYBOOK : CURT01VF - AMER TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT01VF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-PORT-OF-LOADING       PIC X(5).
           05  CURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURT-INSURED-NAME          PIC X(60).
           05  CURT-VOYAGE-REF            PIC X(16).
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-QUANTITY              PIC S9(9) COMP.
           05  CURT-LIEN-FLAG             PIC X.
           05  CURT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURT-EXPIRY-DATE           PIC 9(8).
           05  CURT-EXPIRY-DATE-R REDEFINES CURT-EXPIRY-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-SETTLEMENT-DATE       PIC 9(8).
           05  CURT-SETTLEMENT-DATE-R REDEFINES CURT-SETTLEMENT-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-EFFECTIVE-DATE        PIC 9(8).
           05  CURT-EFFECTIVE-DATE-R REDEFINES CURT-EFFECTIVE-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-CARGO-CLASS           PIC X(4).
           05  CURT-FILLER          PIC X(19).
