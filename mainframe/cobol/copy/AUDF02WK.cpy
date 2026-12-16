      * ==================================================================
      * COPYBOOK : AUDF02WK - IBERIA FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF02WK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-CARGO-CLASS           PIC X(4).
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-SURVEYOR-REF          PIC X(12).
           05  AUDF-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDF-PERIL-CODE            PIC X(4).
           05  AUDF-CREATED-TS            PIC X(26).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-INSURED-NAME          PIC X(60).
           05  AUDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-CANCELLED-FLAG        PIC X.
           05  AUDF-FILLER          PIC X(36).
