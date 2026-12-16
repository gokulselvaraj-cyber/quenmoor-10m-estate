      * ==================================================================
      * COPYBOOK : LIMR06ZE - NORDIC1REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR06ZE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-TREATY-REF            PIC X(12).
           05  LIMR-LINE-COUNT            PIC S9(9) COMP.
           05  LIMR-EFFECTIVE-DATE        PIC 9(8).
           05  LIMR-EFFECTIVE-DATE-R REDEFINES LIMR-EFFECTIVE-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-PORT-OF-LOADING       PIC X(5).
           05  LIMR-CANCELLED-FLAG        PIC X.
           05  LIMR-CURRENCY-CODE         PIC X(3).
           05  LIMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMR-PRIORITY              PIC S9(9) COMP.
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-CONTACT-EMAIL         PIC X(80).
           05  LIMR-EXPIRY-DATE           PIC 9(8).
           05  LIMR-EXPIRY-DATE-R REDEFINES LIMR-EXPIRY-DATE.
               10  LIMR-YYYY  PIC 9(4).
               10  LIMR-MM    PIC 99.
               10  LIMR-DD    PIC 99.
           05  LIMR-FILLER          PIC X(18).
