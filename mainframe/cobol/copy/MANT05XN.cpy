      * ==================================================================
      * COPYBOOK : MANT05XN - APAC1TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT05XN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-BROKER-REF            PIC X(14).
           05  MANT-PORT-OF-DISCHARGE     PIC X(5).
           05  MANT-CREATED-TS            PIC X(26).
           05  MANT-VOYAGE-REF            PIC X(16).
           05  MANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANT-VESSEL-NAME           PIC X(40).
           05  MANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANT-CANCELLED-FLAG        PIC X.
           05  MANT-EXPIRY-DATE           PIC 9(8).
           05  MANT-EXPIRY-DATE-R REDEFINES MANT-EXPIRY-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-FILLER          PIC X(27).
