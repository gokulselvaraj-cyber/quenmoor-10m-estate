      * ==================================================================
      * COPYBOOK : VOYO06MO - AMER1OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO06MO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(16).
           05  VOYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYO-BROKER-REF            PIC X(14).
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYO-CARGO-CLASS           PIC X(4).
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-VOYAGE-REF            PIC X(16).
           05  VOYO-PERIL-CODE            PIC X(4).
           05  VOYO-FILLER          PIC X(16).
