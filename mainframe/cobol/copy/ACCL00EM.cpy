      * ==================================================================
      * COPYBOOK : ACCL00EM - LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL00EM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(16).
           05  ACCL-CREATED-BY            PIC X(12).
           05  ACCL-APPROVED-FLAG         PIC X.
           05  ACCL-CANCELLED-FLAG        PIC X.
           05  ACCL-VESSEL-NAME           PIC X(40).
           05  ACCL-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCL-CARGO-CLASS           PIC X(4).
           05  ACCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCL-PORT-OF-LOADING       PIC X(5).
           05  ACCL-BROKER-REF            PIC X(14).
           05  ACCL-LINE-COUNT            PIC S9(9) COMP.
           05  ACCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-PRIORITY              PIC S9(9) COMP.
           05  ACCL-FILLER          PIC X(38).
