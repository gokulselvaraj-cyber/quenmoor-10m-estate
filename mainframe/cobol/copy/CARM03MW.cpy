      * ==================================================================
      * COPYBOOK : CARM03MW - GULF MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM03MW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(16).
           05  CARM-PORT-OF-DISCHARGE     PIC X(5).
           05  CARM-BROKER-REF            PIC X(14).
           05  CARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARM-EXPIRY-DATE           PIC 9(8).
           05  CARM-EXPIRY-DATE-R REDEFINES CARM-EXPIRY-DATE.
               10  CARM-YYYY  PIC 9(4).
               10  CARM-MM    PIC 99.
               10  CARM-DD    PIC 99.
           05  CARM-CREATED-BY            PIC X(12).
           05  CARM-LIEN-FLAG             PIC X.
           05  CARM-LINE-COUNT            PIC S9(9) COMP.
           05  CARM-VOYAGE-REF            PIC X(16).
           05  CARM-UPDATED-TS            PIC X(26).
           05  CARM-FILLER          PIC X(24).
