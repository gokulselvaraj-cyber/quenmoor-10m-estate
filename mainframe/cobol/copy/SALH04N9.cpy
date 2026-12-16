      * ==================================================================
      * COPYBOOK : SALH04N9 - LEVANT HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH04N9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(10).
           05  SALH-APPROVED-FLAG         PIC X.
           05  SALH-EXPIRY-DATE           PIC 9(8).
           05  SALH-EXPIRY-DATE-R REDEFINES SALH-EXPIRY-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-CONTACT-EMAIL         PIC X(80).
           05  SALH-VOYAGE-REF            PIC X(16).
           05  SALH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALH-PRIORITY              PIC S9(9) COMP.
           05  SALH-CANCELLED-FLAG        PIC X.
           05  SALH-FILLER          PIC X(37).
