      * ==================================================================
      * COPYBOOK : RENH022H - AMER HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH022H.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(16).
           05  RENH-VESSEL-NAME           PIC X(40).
           05  RENH-LIEN-FLAG             PIC X.
           05  RENH-INSURED-NAME          PIC X(60).
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-PORT-OF-DISCHARGE     PIC X(5).
           05  RENH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENH-VOYAGE-REF            PIC X(16).
           05  RENH-STATUS-CODE           PIC X(3).
           05  RENH-FILLER          PIC X(33).
