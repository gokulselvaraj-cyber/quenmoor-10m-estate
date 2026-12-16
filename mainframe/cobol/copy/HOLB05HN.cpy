      * ==================================================================
      * COPYBOOK : HOLB05HN - EMEA1BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB05HN.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-COUNTRY-CODE          PIC X(2).
           05  HOLB-STATUS-CODE           PIC X(3).
           05  HOLB-EXPIRY-DATE           PIC 9(8).
           05  HOLB-EXPIRY-DATE-R REDEFINES HOLB-EXPIRY-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-EFFECTIVE-DATE        PIC 9(8).
           05  HOLB-EFFECTIVE-DATE-R REDEFINES HOLB-EFFECTIVE-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLB-REMARKS               PIC X(120).
           05  HOLB-TREATY-REF            PIC X(12).
           05  HOLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLB-SURVEYOR-REF          PIC X(12).
           05  HOLB-FILLER          PIC X(27).
