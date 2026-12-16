      * ==================================================================
      * COPYBOOK : COMT0026 - TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT0026.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(10).
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-SURVEYOR-REF          PIC X(12).
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-CREATED-BY            PIC X(12).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMT-LIEN-FLAG             PIC X.
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-FILLER          PIC X(22).
