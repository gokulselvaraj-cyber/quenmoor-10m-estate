      * ==================================================================
      * COPYBOOK : CONH02DY - NORDIC HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH02DY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-PORT-OF-LOADING       PIC X(5).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-FILLER          PIC X(38).
