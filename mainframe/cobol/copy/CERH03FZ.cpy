      * ==================================================================
      * COPYBOOK : CERH03FZ - GULF HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH03FZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-STATUS-CODE           PIC X(3).
           05  CERH-PERIL-CODE            PIC X(4).
           05  CERH-LINE-COUNT            PIC S9(9) COMP.
           05  CERH-CREATED-BY            PIC X(12).
           05  CERH-EXPIRY-DATE           PIC 9(8).
           05  CERH-EXPIRY-DATE-R REDEFINES CERH-EXPIRY-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERH-INSURED-NAME          PIC X(60).
           05  CERH-PRIORITY              PIC S9(9) COMP.
           05  CERH-FILLER          PIC X(39).
