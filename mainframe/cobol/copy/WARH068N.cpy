      * ==================================================================
      * COPYBOOK : WARH068N - AMER1HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH068N.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(10).
           05  WARH-SETTLEMENT-DATE       PIC 9(8).
           05  WARH-SETTLEMENT-DATE-R REDEFINES WARH-SETTLEMENT-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-STATUS-CODE           PIC X(3).
           05  WARH-PORT-OF-LOADING       PIC X(5).
           05  WARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARH-INSURED-NAME          PIC X(60).
           05  WARH-PORT-OF-DISCHARGE     PIC X(5).
           05  WARH-EFFECTIVE-DATE        PIC 9(8).
           05  WARH-EFFECTIVE-DATE-R REDEFINES WARH-EFFECTIVE-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-TREATY-REF            PIC X(12).
           05  WARH-FILLER          PIC X(39).
