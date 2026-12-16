      * ==================================================================
      * COPYBOOK : CARL075K - NORDIC1LIABILITY CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARL075K.
           05  CARL-REC-TYPE        PIC X(2).
           05  CARL-CARRIER-NO            PIC X(12).
           05  CARL-LIABILITY-REF         PIC X(10).
           05  CARL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARL-UPDATED-TS            PIC X(26).
           05  CARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARL-REMARKS               PIC X(120).
           05  CARL-EFFECTIVE-DATE        PIC 9(8).
           05  CARL-EFFECTIVE-DATE-R REDEFINES CARL-EFFECTIVE-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-CREATED-TS            PIC X(26).
           05  CARL-LIEN-FLAG             PIC X.
           05  CARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARL-EXPIRY-DATE           PIC 9(8).
           05  CARL-EXPIRY-DATE-R REDEFINES CARL-EXPIRY-DATE.
               10  CARL-YYYY  PIC 9(4).
               10  CARL-MM    PIC 99.
               10  CARL-DD    PIC 99.
           05  CARL-PORT-OF-DISCHARGE     PIC X(5).
           05  CARL-FILLER          PIC X(24).
