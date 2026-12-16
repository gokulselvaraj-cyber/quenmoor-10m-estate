      * ==================================================================
      * COPYBOOK : TARL03EH - GULF LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL03EH.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(16).
           05  TARL-STATUS-CODE           PIC X(3).
           05  TARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARL-REMARKS               PIC X(120).
           05  TARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARL-VOYAGE-REF            PIC X(16).
           05  TARL-CANCELLED-FLAG        PIC X.
           05  TARL-INSURED-NAME          PIC X(60).
           05  TARL-CREATED-TS            PIC X(26).
           05  TARL-TREATY-REF            PIC X(12).
           05  TARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARL-PORT-OF-LOADING       PIC X(5).
           05  TARL-FILLER          PIC X(33).
