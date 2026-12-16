      * ==================================================================
      * COPYBOOK : INSR06LA - AMER1REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR06LA.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-CONTACT-EMAIL         PIC X(80).
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-REMARKS               PIC X(120).
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-SETTLEMENT-DATE       PIC 9(8).
           05  INSR-SETTLEMENT-DATE-R REDEFINES INSR-SETTLEMENT-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-FILLER          PIC X(38).
