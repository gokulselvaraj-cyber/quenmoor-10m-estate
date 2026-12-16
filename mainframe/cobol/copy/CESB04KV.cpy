      * ==================================================================
      * COPYBOOK : CESB04KV - LEVANT BROKER CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESB04KV.
           05  CESB-REC-TYPE        PIC X(2).
           05  CESB-CESSION-NO            PIC X(12).
           05  CESB-BROKER-REF            PIC X(12).
           05  CESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESB-VOYAGE-REF            PIC X(16).
           05  CESB-CREATED-TS            PIC X(26).
           05  CESB-LINE-COUNT            PIC S9(9) COMP.
           05  CESB-SURVEYOR-REF          PIC X(12).
           05  CESB-PORT-OF-DISCHARGE     PIC X(5).
           05  CESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESB-REMARKS               PIC X(120).
           05  CESB-APPROVED-FLAG         PIC X.
           05  CESB-FILLER          PIC X(23).
