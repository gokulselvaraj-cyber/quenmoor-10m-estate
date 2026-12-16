      * ==================================================================
      * COPYBOOK : SLIF059T - EMEA1FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF059T.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(10).
           05  SLIF-CARGO-CLASS           PIC X(4).
           05  SLIF-BROKER-REF            PIC X(14).
           05  SLIF-TREATY-REF            PIC X(12).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIF-PRIORITY              PIC S9(9) COMP.
           05  SLIF-CREATED-TS            PIC X(26).
           05  SLIF-LIEN-FLAG             PIC X.
           05  SLIF-VOYAGE-REF            PIC X(16).
           05  SLIF-PORT-OF-LOADING       PIC X(5).
           05  SLIF-FILLER          PIC X(33).
