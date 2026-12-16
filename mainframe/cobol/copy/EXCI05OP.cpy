      * ==================================================================
      * COPYBOOK : EXCI05OP - APAC1INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI05OP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-PORT-OF-LOADING       PIC X(5).
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-SURVEYOR-REF          PIC X(12).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-FILLER          PIC X(17).
