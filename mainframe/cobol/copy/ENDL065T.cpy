      * ==================================================================
      * COPYBOOK : ENDL065T - AMER1LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL065T.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(12).
           05  ENDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDL-CONTACT-EMAIL         PIC X(80).
           05  ENDL-PORT-OF-LOADING       PIC X(5).
           05  ENDL-CREATED-BY            PIC X(12).
           05  ENDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-APPROVED-FLAG         PIC X.
           05  ENDL-CREATED-TS            PIC X(26).
           05  ENDL-REMARKS               PIC X(120).
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-PRIORITY              PIC S9(9) COMP.
           05  ENDL-FILLER          PIC X(33).
