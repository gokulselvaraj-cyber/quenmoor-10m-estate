      * ==================================================================
      * COPYBOOK : CANH03OU - GULF HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH03OU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(16).
           05  CANH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-VOYAGE-REF            PIC X(16).
           05  CANH-TREATY-REF            PIC X(12).
           05  CANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANH-CONTACT-EMAIL         PIC X(80).
           05  CANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANH-PORT-OF-LOADING       PIC X(5).
           05  CANH-LIEN-FLAG             PIC X.
           05  CANH-REMARKS               PIC X(120).
           05  CANH-FILLER          PIC X(22).
