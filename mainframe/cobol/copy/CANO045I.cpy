      * ==================================================================
      * COPYBOOK : CANO045I - BALTIC OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO045I.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-LINE-COUNT            PIC S9(9) COMP.
           05  CANO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANO-STATUS-CODE           PIC X(3).
           05  CANO-CANCELLED-FLAG        PIC X.
           05  CANO-UPDATED-TS            PIC X(26).
           05  CANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANO-SURVEYOR-REF          PIC X(12).
           05  CANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANO-FILLER          PIC X(22).
