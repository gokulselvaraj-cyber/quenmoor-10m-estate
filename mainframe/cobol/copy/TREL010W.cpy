      * ==================================================================
      * COPYBOOK : TREL010W - EMEA LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL010W.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(16).
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-CREATED-BY            PIC X(12).
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-UPDATED-TS            PIC X(26).
           05  TREL-SURVEYOR-REF          PIC X(12).
           05  TREL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREL-PERIL-CODE            PIC X(4).
           05  TREL-FILLER          PIC X(24).
