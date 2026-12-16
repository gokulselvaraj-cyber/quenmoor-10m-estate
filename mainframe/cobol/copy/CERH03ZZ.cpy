      * ==================================================================
      * COPYBOOK : CERH03ZZ - BALTIC HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH03ZZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(10).
           05  CERH-LINE-COUNT            PIC S9(9) COMP.
           05  CERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERH-SURVEYOR-REF          PIC X(12).
           05  CERH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERH-PRIORITY              PIC S9(9) COMP.
           05  CERH-EFFECTIVE-DATE        PIC 9(8).
           05  CERH-EFFECTIVE-DATE-R REDEFINES CERH-EFFECTIVE-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-FILLER          PIC X(39).
