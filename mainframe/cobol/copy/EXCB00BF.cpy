      * ==================================================================
      * COPYBOOK : EXCB00BF - BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB00BF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCB-CREATED-TS            PIC X(26).
           05  EXCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-VESSEL-NAME           PIC X(40).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-FILLER          PIC X(19).
