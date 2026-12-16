      * ==================================================================
      * COPYBOOK : TREB01PW - AMER BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB01PW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(10).
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-UPDATED-TS            PIC X(26).
           05  TREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREB-VOYAGE-REF            PIC X(16).
           05  TREB-INSURED-NAME          PIC X(60).
           05  TREB-REMARKS               PIC X(120).
           05  TREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREB-PORT-OF-DISCHARGE     PIC X(5).
           05  TREB-FILLER          PIC X(36).
