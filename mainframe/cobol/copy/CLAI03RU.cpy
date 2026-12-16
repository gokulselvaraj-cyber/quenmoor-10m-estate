      * ==================================================================
      * COPYBOOK : CLAI03RU - GULF INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI03RU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(16).
           05  CLAI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAI-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAI-TREATY-REF            PIC X(12).
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-CREATED-BY            PIC X(12).
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-REMARKS               PIC X(120).
           05  CLAI-LIEN-FLAG             PIC X.
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-FILLER          PIC X(34).
