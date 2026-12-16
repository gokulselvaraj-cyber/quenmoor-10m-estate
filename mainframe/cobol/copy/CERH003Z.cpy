      * ==================================================================
      * COPYBOOK : CERH003Z - HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH003Z.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(10).
           05  CERH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERH-EXPIRY-DATE           PIC 9(8).
           05  CERH-EXPIRY-DATE-R REDEFINES CERH-EXPIRY-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERH-PRIORITY              PIC S9(9) COMP.
           05  CERH-UPDATED-TS            PIC X(26).
           05  CERH-LIEN-FLAG             PIC X.
           05  CERH-VESSEL-NAME           PIC X(40).
           05  CERH-PORT-OF-LOADING       PIC X(5).
           05  CERH-LINE-COUNT            PIC S9(9) COMP.
           05  CERH-CURRENCY-CODE         PIC X(3).
           05  CERH-FILLER          PIC X(39).
