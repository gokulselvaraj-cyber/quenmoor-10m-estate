      * ==================================================================
      * COPYBOOK : LINH05X6 - APAC1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH05X6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(12).
           05  LINH-VOYAGE-REF            PIC X(16).
           05  LINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINH-PERIL-CODE            PIC X(4).
           05  LINH-EXPIRY-DATE           PIC 9(8).
           05  LINH-EXPIRY-DATE-R REDEFINES LINH-EXPIRY-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-VESSEL-NAME           PIC X(40).
           05  LINH-SURVEYOR-REF          PIC X(12).
           05  LINH-PRIORITY              PIC S9(9) COMP.
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-BROKER-REF            PIC X(14).
           05  LINH-QUANTITY              PIC S9(9) COMP.
           05  LINH-FILLER          PIC X(34).
