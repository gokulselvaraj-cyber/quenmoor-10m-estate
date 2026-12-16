      * ==================================================================
      * COPYBOOK : RECL07P8 - IBERIA1LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL07P8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-PORT-OF-DISCHARGE     PIC X(5).
           05  RECL-LIEN-FLAG             PIC X.
           05  RECL-PORT-OF-LOADING       PIC X(5).
           05  RECL-FILLER          PIC X(36).
