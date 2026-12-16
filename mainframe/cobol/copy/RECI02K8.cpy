      * ==================================================================
      * COPYBOOK : RECI02K8 - NORDIC INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI02K8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-SETTLEMENT-DATE       PIC 9(8).
           05  RECI-SETTLEMENT-DATE-R REDEFINES RECI-SETTLEMENT-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-PORT-OF-LOADING       PIC X(5).
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-CREATED-BY            PIC X(12).
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-FILLER          PIC X(24).
