      * ==================================================================
      * COPYBOOK : ROUO06NC - AMER1OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO06NC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(16).
           05  ROUO-CONTACT-EMAIL         PIC X(80).
           05  ROUO-BROKER-REF            PIC X(14).
           05  ROUO-PERIL-CODE            PIC X(4).
           05  ROUO-VOYAGE-REF            PIC X(16).
           05  ROUO-CANCELLED-FLAG        PIC X.
           05  ROUO-EFFECTIVE-DATE        PIC 9(8).
           05  ROUO-EFFECTIVE-DATE-R REDEFINES ROUO-EFFECTIVE-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUO-FILLER          PIC X(16).
