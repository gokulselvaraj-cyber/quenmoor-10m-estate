      * ==================================================================
      * COPYBOOK : CLAM00Y6 - EMEA MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM00Y6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-UPDATED-TS            PIC X(26).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-FILLER          PIC X(22).
