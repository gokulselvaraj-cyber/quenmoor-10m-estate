      * ==================================================================
      * COPYBOOK : RECL06L8 - AMER1LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL06L8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-APPROVED-FLAG         PIC X.
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-STATUS-CODE           PIC X(3).
           05  RECL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECL-CANCELLED-FLAG        PIC X.
           05  RECL-PORT-OF-DISCHARGE     PIC X(5).
           05  RECL-FILLER          PIC X(36).
