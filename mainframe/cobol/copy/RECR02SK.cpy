      * ==================================================================
      * COPYBOOK : RECR02SK - IBERIA REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR02SK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-CARGO-CLASS           PIC X(4).
           05  RECR-BROKER-REF            PIC X(14).
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-FILLER          PIC X(36).
