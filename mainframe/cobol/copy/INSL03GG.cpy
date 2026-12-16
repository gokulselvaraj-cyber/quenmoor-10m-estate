      * ==================================================================
      * COPYBOOK : INSL03GG - GULF LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL03GG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-REMARKS               PIC X(120).
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-CARGO-CLASS           PIC X(4).
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-FILLER          PIC X(32).
