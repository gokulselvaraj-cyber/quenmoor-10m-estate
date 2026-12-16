      * ==================================================================
      * COPYBOOK : CARL04DK - BALTIC LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL04DK.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(10).
           05  CARL-STATUS-CODE           PIC X(3).
           05  CARL-EFFECTIVE-DATE        PIC 9(8).
           05  CARL-EFFECTIVE-DATE-R REDEFINES CARL-EFFECTIVE-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-REMARKS               PIC X(120).
           05  CARL-INSURED-NAME          PIC X(60).
           05  CARL-PORT-OF-DISCHARGE     PIC X(5).
           05  CARL-PRIORITY              PIC S9(9) COMP.
           05  CARL-FILLER          PIC X(24).
