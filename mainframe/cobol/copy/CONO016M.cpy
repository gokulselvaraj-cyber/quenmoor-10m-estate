      * ==================================================================
      * COPYBOOK : CONO016M - APAC OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO016M.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONO-APPROVED-FLAG         PIC X.
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-INSURED-NAME          PIC X(60).
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-EFFECTIVE-DATE        PIC 9(8).
           05  CONO-EFFECTIVE-DATE-R REDEFINES CONO-EFFECTIVE-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-COUNTRY-CODE          PIC X(2).
           05  CONO-PRIORITY              PIC S9(9) COMP.
           05  CONO-FILLER          PIC X(38).
