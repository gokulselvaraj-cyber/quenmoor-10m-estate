      * ==================================================================
      * COPYBOOK : LEDF00FP - FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF00FP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(16).
           05  LEDF-TREATY-REF            PIC X(12).
           05  LEDF-UPDATED-TS            PIC X(26).
           05  LEDF-VOYAGE-REF            PIC X(16).
           05  LEDF-BROKER-REF            PIC X(14).
           05  LEDF-LIEN-FLAG             PIC X.
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-CREATED-TS            PIC X(26).
           05  LEDF-FILLER          PIC X(29).
