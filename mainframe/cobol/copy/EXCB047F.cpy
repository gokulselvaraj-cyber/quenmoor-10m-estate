      * ==================================================================
      * COPYBOOK : EXCB047F - BALTIC BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB047F.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-INSURED-NAME          PIC X(60).
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-PRIORITY              PIC S9(9) COMP.
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-SURVEYOR-REF          PIC X(12).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-STATUS-CODE           PIC X(3).
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-FILLER          PIC X(19).
