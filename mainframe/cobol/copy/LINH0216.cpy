      * ==================================================================
      * COPYBOOK : LINH0216 - AMER HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH0216.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(16).
           05  LINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINH-REMARKS               PIC X(120).
           05  LINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINH-EFFECTIVE-DATE        PIC 9(8).
           05  LINH-EFFECTIVE-DATE-R REDEFINES LINH-EFFECTIVE-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-CANCELLED-FLAG        PIC X.
           05  LINH-TREATY-REF            PIC X(12).
           05  LINH-PRIORITY              PIC S9(9) COMP.
           05  LINH-FILLER          PIC X(34).
