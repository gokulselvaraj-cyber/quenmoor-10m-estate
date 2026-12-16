      * ==================================================================
      * COPYBOOK : CONS082Y - GULF1STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS082Y.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-EFFECTIVE-DATE        PIC 9(8).
           05  CONS-EFFECTIVE-DATE-R REDEFINES CONS-EFFECTIVE-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-CURRENCY-CODE         PIC X(3).
           05  CONS-CONTACT-EMAIL         PIC X(80).
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-FILLER          PIC X(26).
