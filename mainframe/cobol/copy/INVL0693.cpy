      * ==================================================================
      * COPYBOOK : INVL0693 - AMER1LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL0693.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(12).
           05  INVL-EFFECTIVE-DATE        PIC 9(8).
           05  INVL-EFFECTIVE-DATE-R REDEFINES INVL-EFFECTIVE-DATE.
               10  INVL-YYYY  PIC 9(4).
               10  INVL-MM    PIC 99.
               10  INVL-DD    PIC 99.
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-INSURED-NAME          PIC X(60).
           05  INVL-CARGO-CLASS           PIC X(4).
           05  INVL-PORT-OF-DISCHARGE     PIC X(5).
           05  INVL-PERIL-CODE            PIC X(4).
           05  INVL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVL-APPROVED-FLAG         PIC X.
           05  INVL-VESSEL-NAME           PIC X(40).
           05  INVL-STATUS-CODE           PIC X(3).
           05  INVL-FILLER          PIC X(31).
