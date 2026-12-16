      * ==================================================================
      * COPYBOOK : ROUI06A0 - AMER1INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI06A0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(16).
           05  ROUI-LIEN-FLAG             PIC X.
           05  ROUI-SETTLEMENT-DATE       PIC 9(8).
           05  ROUI-SETTLEMENT-DATE-R REDEFINES ROUI-SETTLEMENT-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-CANCELLED-FLAG        PIC X.
           05  ROUI-EXPIRY-DATE           PIC 9(8).
           05  ROUI-EXPIRY-DATE-R REDEFINES ROUI-EXPIRY-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-REMARKS               PIC X(120).
           05  ROUI-APPROVED-FLAG         PIC X.
           05  ROUI-FILLER          PIC X(16).
