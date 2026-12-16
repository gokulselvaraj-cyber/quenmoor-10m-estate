      * ==================================================================
      * COPYBOOK : MANI06UZ - NORDIC1INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI06UZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(12).
           05  MANI-PERIL-CODE            PIC X(4).
           05  MANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANI-CURRENCY-CODE         PIC X(3).
           05  MANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANI-EXPIRY-DATE           PIC 9(8).
           05  MANI-EXPIRY-DATE-R REDEFINES MANI-EXPIRY-DATE.
               10  MANI-YYYY  PIC 9(4).
               10  MANI-MM    PIC 99.
               10  MANI-DD    PIC 99.
           05  MANI-LIEN-FLAG             PIC X.
           05  MANI-REMARKS               PIC X(120).
           05  MANI-BROKER-REF            PIC X(14).
           05  MANI-APPROVED-FLAG         PIC X.
           05  MANI-QUANTITY              PIC S9(9) COMP.
           05  MANI-FILLER          PIC X(27).
