      * ==================================================================
      * COPYBOOK : EXCH079D - IBERIA1HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH079D.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-CANCELLED-FLAG        PIC X.
           05  EXCH-EXPIRY-DATE           PIC 9(8).
           05  EXCH-EXPIRY-DATE-R REDEFINES EXCH-EXPIRY-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
