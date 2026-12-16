      * ==================================================================
      * COPYBOOK : EXCL06XP - NORDIC1LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL06XP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-LINE-COUNT            PIC S9(9) COMP.
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-REMARKS               PIC X(120).
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-FILLER          PIC X(29).
