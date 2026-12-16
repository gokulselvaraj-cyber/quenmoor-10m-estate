      * ==================================================================
      * COPYBOOK : WARH02CN - NORDIC HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH02CN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(10).
           05  WARH-BROKER-REF            PIC X(14).
           05  WARH-EFFECTIVE-DATE        PIC 9(8).
           05  WARH-EFFECTIVE-DATE-R REDEFINES WARH-EFFECTIVE-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARH-EXPIRY-DATE           PIC 9(8).
           05  WARH-EXPIRY-DATE-R REDEFINES WARH-EXPIRY-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-PRIORITY              PIC S9(9) COMP.
           05  WARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARH-CREATED-TS            PIC X(26).
           05  WARH-CANCELLED-FLAG        PIC X.
           05  WARH-CONTACT-EMAIL         PIC X(80).
           05  WARH-FILLER          PIC X(39).
