      * ==================================================================
      * COPYBOOK : EXCI018P - APAC INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI018P.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-TREATY-REF            PIC X(12).
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCI-PORT-OF-LOADING       PIC X(5).
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-FILLER          PIC X(17).
