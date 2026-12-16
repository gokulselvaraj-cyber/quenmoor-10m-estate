      * ==================================================================
      * COPYBOOK : LEDI03G1 - GULF INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI03G1.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(12).
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDI-STATUS-CODE           PIC X(3).
           05  LEDI-TREATY-REF            PIC X(12).
           05  LEDI-QUANTITY              PIC S9(9) COMP.
           05  LEDI-SETTLEMENT-DATE       PIC 9(8).
           05  LEDI-SETTLEMENT-DATE-R REDEFINES LEDI-SETTLEMENT-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-CONTACT-EMAIL         PIC X(80).
           05  LEDI-CREATED-TS            PIC X(26).
           05  LEDI-FILLER          PIC X(17).
