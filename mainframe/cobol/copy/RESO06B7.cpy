      * ==================================================================
      * COPYBOOK : RESO06B7 - AMER1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO06B7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(10).
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-REMARKS               PIC X(120).
           05  RESO-CREATED-TS            PIC X(26).
           05  RESO-INSURED-NAME          PIC X(60).
           05  RESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESO-UPDATED-TS            PIC X(26).
           05  RESO-EXPIRY-DATE           PIC 9(8).
           05  RESO-EXPIRY-DATE-R REDEFINES RESO-EXPIRY-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESO-STATUS-CODE           PIC X(3).
           05  RESO-TREATY-REF            PIC X(12).
           05  RESO-LIEN-FLAG             PIC X.
           05  RESO-FILLER          PIC X(35).
