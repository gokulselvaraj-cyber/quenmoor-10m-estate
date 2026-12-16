      * ==================================================================
      * COPYBOOK : RECL04TB - LEVANT LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL04TB.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-REMARKS               PIC X(120).
           05  RECL-VESSEL-NAME           PIC X(40).
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECL-CANCELLED-FLAG        PIC X.
           05  RECL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-UPDATED-TS            PIC X(26).
           05  RECL-FILLER          PIC X(39).
