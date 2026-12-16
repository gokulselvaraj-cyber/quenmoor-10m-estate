      * ==================================================================
      * COPYBOOK : HOLR04BZ - BALTIC REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR04BZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLR-PORT-OF-LOADING       PIC X(5).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLR-CANCELLED-FLAG        PIC X.
           05  HOLR-VOYAGE-REF            PIC X(16).
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-TREATY-REF            PIC X(12).
           05  HOLR-REMARKS               PIC X(120).
           05  HOLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
