      * ==================================================================
      * COPYBOOK : LEDI07W1 - GULF1INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI07W1.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(12).
           05  LEDI-PORT-OF-LOADING       PIC X(5).
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDI-EXPIRY-DATE           PIC 9(8).
           05  LEDI-EXPIRY-DATE-R REDEFINES LEDI-EXPIRY-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-VOYAGE-REF            PIC X(16).
           05  LEDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-CANCELLED-FLAG        PIC X.
           05  LEDI-SETTLEMENT-DATE       PIC 9(8).
           05  LEDI-SETTLEMENT-DATE-R REDEFINES LEDI-SETTLEMENT-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-BROKER-REF            PIC X(14).
           05  LEDI-STATUS-CODE           PIC X(3).
           05  LEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-FILLER          PIC X(17).
