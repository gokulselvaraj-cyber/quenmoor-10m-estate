      * ==================================================================
      * COPYBOOK : ROUO02RC - NORDIC OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO02RC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(10).
           05  ROUO-PRIORITY              PIC S9(9) COMP.
           05  ROUO-LINE-COUNT            PIC S9(9) COMP.
           05  ROUO-CANCELLED-FLAG        PIC X.
           05  ROUO-BROKER-REF            PIC X(14).
           05  ROUO-EFFECTIVE-DATE        PIC 9(8).
           05  ROUO-EFFECTIVE-DATE-R REDEFINES ROUO-EFFECTIVE-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-COUNTRY-CODE          PIC X(2).
           05  ROUO-EXPIRY-DATE           PIC 9(8).
           05  ROUO-EXPIRY-DATE-R REDEFINES ROUO-EXPIRY-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUO-CONTACT-EMAIL         PIC X(80).
           05  ROUO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUO-STATUS-CODE           PIC X(3).
           05  ROUO-FILLER          PIC X(16).
