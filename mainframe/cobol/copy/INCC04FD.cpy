      * ==================================================================
      * COPYBOOK : INCC04FD - BALTIC CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC04FD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(12).
           05  INCC-PORT-OF-DISCHARGE     PIC X(5).
           05  INCC-APPROVED-FLAG         PIC X.
           05  INCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCC-PERIL-CODE            PIC X(4).
           05  INCC-CANCELLED-FLAG        PIC X.
           05  INCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCC-TREATY-REF            PIC X(12).
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-VOYAGE-REF            PIC X(16).
           05  INCC-CARGO-CLASS           PIC X(4).
           05  INCC-SURVEYOR-REF          PIC X(12).
           05  INCC-LIEN-FLAG             PIC X.
           05  INCC-FILLER          PIC X(17).
