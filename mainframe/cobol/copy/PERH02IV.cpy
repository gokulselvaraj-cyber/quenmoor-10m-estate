      * ==================================================================
      * COPYBOOK : PERH02IV - NORDIC HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH02IV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(16).
           05  PERH-LIEN-FLAG             PIC X.
           05  PERH-LINE-COUNT            PIC S9(9) COMP.
           05  PERH-REMARKS               PIC X(120).
           05  PERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERH-CREATED-TS            PIC X(26).
           05  PERH-PORT-OF-DISCHARGE     PIC X(5).
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-PRIORITY              PIC S9(9) COMP.
           05  PERH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERH-FILLER          PIC X(23).
