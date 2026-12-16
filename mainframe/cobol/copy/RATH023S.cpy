      * ==================================================================
      * COPYBOOK : RATH023S - AMER HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH023S.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(10).
           05  RATH-CONTACT-EMAIL         PIC X(80).
           05  RATH-PORT-OF-LOADING       PIC X(5).
           05  RATH-VESSEL-NAME           PIC X(40).
           05  RATH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATH-REMARKS               PIC X(120).
           05  RATH-APPROVED-FLAG         PIC X.
           05  RATH-VOYAGE-REF            PIC X(16).
           05  RATH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-BROKER-REF            PIC X(14).
           05  RATH-CREATED-TS            PIC X(26).
           05  RATH-FILLER          PIC X(32).
