      * ==================================================================
      * COPYBOOK : RECB00IB - BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB00IB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(10).
           05  RECB-LIEN-FLAG             PIC X.
           05  RECB-CANCELLED-FLAG        PIC X.
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-PORT-OF-DISCHARGE     PIC X(5).
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-FILLER          PIC X(27).
