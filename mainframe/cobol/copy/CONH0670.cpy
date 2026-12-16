      * ==================================================================
      * COPYBOOK : CONH0670 - AMER1HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH0670.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONH-INSURED-NAME          PIC X(60).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-UPDATED-TS            PIC X(26).
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-FILLER          PIC X(28).
