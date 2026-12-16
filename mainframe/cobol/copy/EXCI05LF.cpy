      * ==================================================================
      * COPYBOOK : EXCI05LF - APAC1INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI05LF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-FILLER          PIC X(19).
