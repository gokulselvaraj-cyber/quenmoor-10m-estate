      * ==================================================================
      * COPYBOOK : SLIF06XT - NORDIC1FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF06XT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(10).
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIF-SURVEYOR-REF          PIC X(12).
           05  SLIF-INSURED-NAME          PIC X(60).
           05  SLIF-CREATED-TS            PIC X(26).
           05  SLIF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIF-FILLER          PIC X(33).
