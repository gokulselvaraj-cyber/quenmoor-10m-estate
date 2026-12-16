      * ==================================================================
      * COPYBOOK : ROUM040C - BALTIC MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM040C.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(12).
           05  ROUM-QUANTITY              PIC S9(9) COMP.
           05  ROUM-EFFECTIVE-DATE        PIC 9(8).
           05  ROUM-EFFECTIVE-DATE-R REDEFINES ROUM-EFFECTIVE-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUM-APPROVED-FLAG         PIC X.
           05  ROUM-PORT-OF-LOADING       PIC X(5).
           05  ROUM-CONTACT-EMAIL         PIC X(80).
           05  ROUM-CANCELLED-FLAG        PIC X.
           05  ROUM-BROKER-REF            PIC X(14).
           05  ROUM-VESSEL-NAME           PIC X(40).
           05  ROUM-REMARKS               PIC X(120).
           05  ROUM-UPDATED-TS            PIC X(26).
           05  ROUM-CREATED-TS            PIC X(26).
           05  ROUM-FILLER          PIC X(28).
