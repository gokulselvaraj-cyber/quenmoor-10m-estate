      * ==================================================================
      * COPYBOOK : LINH06H6 - AMER1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH06H6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(16).
           05  LINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINH-PORT-OF-LOADING       PIC X(5).
           05  LINH-BROKER-REF            PIC X(14).
           05  LINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINH-EFFECTIVE-DATE        PIC 9(8).
           05  LINH-EFFECTIVE-DATE-R REDEFINES LINH-EFFECTIVE-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-PERIL-CODE            PIC X(4).
           05  LINH-APPROVED-FLAG         PIC X.
           05  LINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINH-FILLER          PIC X(34).
