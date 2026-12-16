      * ==================================================================
      * COPYBOOK : REFI036J - IBERIA INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI036J.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(10).
           05  REFI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFI-LIEN-FLAG             PIC X.
           05  REFI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFI-PORT-OF-DISCHARGE     PIC X(5).
           05  REFI-BROKER-REF            PIC X(14).
           05  REFI-VOYAGE-REF            PIC X(16).
           05  REFI-CREATED-BY            PIC X(12).
           05  REFI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-CARGO-CLASS           PIC X(4).
           05  REFI-FILLER          PIC X(35).
