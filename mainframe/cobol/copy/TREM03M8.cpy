      * ==================================================================
      * COPYBOOK : TREM03M8 - GULF MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM03M8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(16).
           05  TREM-APPROVED-FLAG         PIC X.
           05  TREM-PORT-OF-LOADING       PIC X(5).
           05  TREM-CANCELLED-FLAG        PIC X.
           05  TREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREM-CREATED-TS            PIC X(26).
           05  TREM-PRIORITY              PIC S9(9) COMP.
           05  TREM-PORT-OF-DISCHARGE     PIC X(5).
           05  TREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREM-REMARKS               PIC X(120).
           05  TREM-UPDATED-TS            PIC X(26).
           05  TREM-LIEN-FLAG             PIC X.
           05  TREM-FILLER          PIC X(24).
