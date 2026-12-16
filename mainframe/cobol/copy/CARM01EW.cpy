      * ==================================================================
      * COPYBOOK : CARM01EW - APAC MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM01EW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(12).
           05  CARM-LIEN-FLAG             PIC X.
           05  CARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARM-UPDATED-TS            PIC X(26).
           05  CARM-PORT-OF-LOADING       PIC X(5).
           05  CARM-VOYAGE-REF            PIC X(16).
           05  CARM-FILLER          PIC X(24).
