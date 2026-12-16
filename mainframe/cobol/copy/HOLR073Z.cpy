      * ==================================================================
      * COPYBOOK : HOLR073Z - NORDIC1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR073Z.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(12).
           05  HOLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-CREATED-BY            PIC X(12).
           05  HOLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLR-VESSEL-NAME           PIC X(40).
           05  HOLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLR-SURVEYOR-REF          PIC X(12).
           05  HOLR-CREATED-TS            PIC X(26).
           05  HOLR-BROKER-REF            PIC X(14).
           05  HOLR-VOYAGE-REF            PIC X(16).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-UPDATED-TS            PIC X(26).
           05  HOLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
