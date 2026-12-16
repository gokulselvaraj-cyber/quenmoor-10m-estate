      * ==================================================================
      * COPYBOOK : BINO0854 - GULF1OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO0854.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(12).
           05  BINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINO-LINE-COUNT            PIC S9(9) COMP.
           05  BINO-PORT-OF-DISCHARGE     PIC X(5).
           05  BINO-CONTACT-EMAIL         PIC X(80).
           05  BINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINO-CREATED-TS            PIC X(26).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-LIEN-FLAG             PIC X.
           05  BINO-CURRENCY-CODE         PIC X(3).
           05  BINO-APPROVED-FLAG         PIC X.
           05  BINO-FILLER          PIC X(32).
