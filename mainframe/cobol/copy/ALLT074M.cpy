      * ==================================================================
      * COPYBOOK : ALLT074M - NORDIC1TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT074M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(16).
           05  ALLT-APPROVED-FLAG         PIC X.
           05  ALLT-BROKER-REF            PIC X(14).
           05  ALLT-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLT-UPDATED-TS            PIC X(26).
           05  ALLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLT-CONTACT-EMAIL         PIC X(80).
           05  ALLT-EFFECTIVE-DATE        PIC 9(8).
           05  ALLT-EFFECTIVE-DATE-R REDEFINES ALLT-EFFECTIVE-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-FILLER          PIC X(38).
