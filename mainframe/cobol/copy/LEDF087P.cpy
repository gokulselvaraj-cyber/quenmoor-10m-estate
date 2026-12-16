      * ==================================================================
      * COPYBOOK : LEDF087P - GULF1FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF087P.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(12).
           05  LEDF-SURVEYOR-REF          PIC X(12).
           05  LEDF-VOYAGE-REF            PIC X(16).
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDF-LIEN-FLAG             PIC X.
           05  LEDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDF-PRIORITY              PIC S9(9) COMP.
           05  LEDF-PERIL-CODE            PIC X(4).
           05  LEDF-LINE-COUNT            PIC S9(9) COMP.
           05  LEDF-CREATED-TS            PIC X(26).
           05  LEDF-UPDATED-TS            PIC X(26).
           05  LEDF-FILLER          PIC X(29).
