      * ==================================================================
      * COPYBOOK : EXCS07YD - GULF1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS07YD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(12).
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-CREATED-BY            PIC X(12).
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-FILLER          PIC X(29).
