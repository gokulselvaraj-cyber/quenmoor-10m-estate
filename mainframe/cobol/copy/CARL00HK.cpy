      * ==================================================================
      * COPYBOOK : CARL00HK - LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL00HK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(16).
           05  CARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARL-EFFECTIVE-DATE        PIC 9(8).
           05  CARL-EFFECTIVE-DATE-R REDEFINES CARL-EFFECTIVE-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-CURRENCY-CODE         PIC X(3).
           05  CARL-TREATY-REF            PIC X(12).
           05  CARL-CARGO-CLASS           PIC X(4).
           05  CARL-PORT-OF-DISCHARGE     PIC X(5).
           05  CARL-PERIL-CODE            PIC X(4).
           05  CARL-FILLER          PIC X(24).
