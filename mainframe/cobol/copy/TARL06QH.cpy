      * ==================================================================
      * COPYBOOK : TARL06QH - NORDIC1LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL06QH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(10).
           05  TARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARL-APPROVED-FLAG         PIC X.
           05  TARL-CREATED-BY            PIC X(12).
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-PORT-OF-DISCHARGE     PIC X(5).
           05  TARL-TREATY-REF            PIC X(12).
           05  TARL-REMARKS               PIC X(120).
           05  TARL-BROKER-REF            PIC X(14).
           05  TARL-LINE-COUNT            PIC S9(9) COMP.
           05  TARL-FILLER          PIC X(33).
