      * ==================================================================
      * COPYBOOK : CURH07PF - IBERIA1HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH07PF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(10).
           05  CURH-VESSEL-NAME           PIC X(40).
           05  CURH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURH-PERIL-CODE            PIC X(4).
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-CARGO-CLASS           PIC X(4).
           05  CURH-PORT-OF-LOADING       PIC X(5).
           05  CURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURH-STATUS-CODE           PIC X(3).
           05  CURH-EXPIRY-DATE           PIC 9(8).
           05  CURH-EXPIRY-DATE-R REDEFINES CURH-EXPIRY-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-REMARKS               PIC X(120).
           05  CURH-CANCELLED-FLAG        PIC X.
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-FILLER          PIC X(19).
