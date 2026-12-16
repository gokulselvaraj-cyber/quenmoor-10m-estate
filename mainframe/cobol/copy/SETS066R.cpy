      * ==================================================================
      * COPYBOOK : SETS066R - AMER1STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS066R.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(12).
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETS-CURRENCY-CODE         PIC X(3).
           05  SETS-PORT-OF-DISCHARGE     PIC X(5).
           05  SETS-SURVEYOR-REF          PIC X(12).
           05  SETS-REMARKS               PIC X(120).
           05  SETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETS-EXPIRY-DATE           PIC 9(8).
           05  SETS-EXPIRY-DATE-R REDEFINES SETS-EXPIRY-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-COUNTRY-CODE          PIC X(2).
           05  SETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETS-FILLER          PIC X(19).
