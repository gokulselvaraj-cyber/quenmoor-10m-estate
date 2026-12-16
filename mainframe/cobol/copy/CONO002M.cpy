      * ==================================================================
      * COPYBOOK : CONO002M - OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO002M.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-REMARKS               PIC X(120).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-SETTLEMENT-DATE       PIC 9(8).
           05  CONO-SETTLEMENT-DATE-R REDEFINES CONO-SETTLEMENT-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-VESSEL-NAME           PIC X(40).
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-COUNTRY-CODE          PIC X(2).
           05  CONO-FILLER          PIC X(38).
