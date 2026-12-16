      * ==================================================================
      * COPYBOOK : INSI080Y - GULF1INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI080Y.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-FILLER          PIC X(26).
