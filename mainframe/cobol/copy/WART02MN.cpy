      * ==================================================================
      * COPYBOOK : WART02MN - NORDIC TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART02MN.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-EFFECTIVE-DATE        PIC 9(8).
           05  WART-EFFECTIVE-DATE-R REDEFINES WART-EFFECTIVE-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-VOYAGE-REF            PIC X(16).
           05  WART-STATUS-CODE           PIC X(3).
           05  WART-PRIORITY              PIC S9(9) COMP.
           05  WART-PORT-OF-LOADING       PIC X(5).
           05  WART-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WART-EXPIRY-DATE           PIC 9(8).
           05  WART-EXPIRY-DATE-R REDEFINES WART-EXPIRY-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-APPROVED-FLAG         PIC X.
           05  WART-FILLER          PIC X(39).
