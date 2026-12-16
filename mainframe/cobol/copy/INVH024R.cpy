      * ==================================================================
      * COPYBOOK : INVH024R - AMER HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH024R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(10).
           05  INVH-VESSEL-NAME           PIC X(40).
           05  INVH-PORT-OF-LOADING       PIC X(5).
           05  INVH-CREATED-BY            PIC X(12).
           05  INVH-EFFECTIVE-DATE        PIC 9(8).
           05  INVH-EFFECTIVE-DATE-R REDEFINES INVH-EFFECTIVE-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-STATUS-CODE           PIC X(3).
           05  INVH-REMARKS               PIC X(120).
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVH-FILLER          PIC X(19).
