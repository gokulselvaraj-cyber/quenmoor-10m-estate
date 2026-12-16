      * ==================================================================
      * COPYBOOK : RESO06V7 - NORDIC1OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO06V7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(10).
           05  RESO-PORT-OF-DISCHARGE     PIC X(5).
           05  RESO-SURVEYOR-REF          PIC X(12).
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-COUNTRY-CODE          PIC X(2).
           05  RESO-LINE-COUNT            PIC S9(9) COMP.
           05  RESO-EXPIRY-DATE           PIC 9(8).
           05  RESO-EXPIRY-DATE-R REDEFINES RESO-EXPIRY-DATE.
               10  RESO-YYYY  PIC 9(4).
               10  RESO-MM    PIC 99.
               10  RESO-DD    PIC 99.
           05  RESO-VESSEL-NAME           PIC X(40).
           05  RESO-CREATED-TS            PIC X(26).
           05  RESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESO-TREATY-REF            PIC X(12).
           05  RESO-FILLER          PIC X(35).
