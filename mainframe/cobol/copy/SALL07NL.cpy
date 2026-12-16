      * ==================================================================
      * COPYBOOK : SALL07NL - IBERIA1LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL07NL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(16).
           05  SALL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-LINE-COUNT            PIC S9(9) COMP.
           05  SALL-CREATED-BY            PIC X(12).
           05  SALL-PORT-OF-LOADING       PIC X(5).
           05  SALL-PORT-OF-DISCHARGE     PIC X(5).
           05  SALL-CONTACT-EMAIL         PIC X(80).
           05  SALL-PERIL-CODE            PIC X(4).
           05  SALL-PRIORITY              PIC S9(9) COMP.
           05  SALL-CANCELLED-FLAG        PIC X.
           05  SALL-LIEN-FLAG             PIC X.
           05  SALL-UPDATED-TS            PIC X(26).
           05  SALL-APPROVED-FLAG         PIC X.
           05  SALL-FILLER          PIC X(25).
