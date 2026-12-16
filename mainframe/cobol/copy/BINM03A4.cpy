      * ==================================================================
      * COPYBOOK : BINM03A4 - IBERIA MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM03A4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(12).
           05  BINM-PERIL-CODE            PIC X(4).
           05  BINM-CANCELLED-FLAG        PIC X.
           05  BINM-REMARKS               PIC X(120).
           05  BINM-QUANTITY              PIC S9(9) COMP.
           05  BINM-PORT-OF-LOADING       PIC X(5).
           05  BINM-APPROVED-FLAG         PIC X.
           05  BINM-PORT-OF-DISCHARGE     PIC X(5).
           05  BINM-LINE-COUNT            PIC S9(9) COMP.
           05  BINM-FILLER          PIC X(20).
