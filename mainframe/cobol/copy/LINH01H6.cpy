      * ==================================================================
      * COPYBOOK : LINH01H6 - APAC HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH01H6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(12).
           05  LINH-VESSEL-NAME           PIC X(40).
           05  LINH-PRIORITY              PIC S9(9) COMP.
           05  LINH-QUANTITY              PIC S9(9) COMP.
           05  LINH-UPDATED-TS            PIC X(26).
           05  LINH-CURRENCY-CODE         PIC X(3).
           05  LINH-STATUS-CODE           PIC X(3).
           05  LINH-COUNTRY-CODE          PIC X(2).
           05  LINH-EFFECTIVE-DATE        PIC 9(8).
           05  LINH-EFFECTIVE-DATE-R REDEFINES LINH-EFFECTIVE-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-FILLER          PIC X(34).
