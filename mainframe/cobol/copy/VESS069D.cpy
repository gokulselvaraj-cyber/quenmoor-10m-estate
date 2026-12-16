      * ==================================================================
      * COPYBOOK : VESS069D - AMER1STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS069D.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(12).
           05  VESS-CONTACT-EMAIL         PIC X(80).
           05  VESS-APPROVED-FLAG         PIC X.
           05  VESS-PERIL-CODE            PIC X(4).
           05  VESS-BROKER-REF            PIC X(14).
           05  VESS-EXPIRY-DATE           PIC 9(8).
           05  VESS-EXPIRY-DATE-R REDEFINES VESS-EXPIRY-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-CURRENCY-CODE         PIC X(3).
           05  VESS-PORT-OF-DISCHARGE     PIC X(5).
           05  VESS-FILLER          PIC X(17).
