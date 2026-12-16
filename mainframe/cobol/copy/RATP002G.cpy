      * ==================================================================
      * COPYBOOK : RATP002G - PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP002G.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(16).
           05  RATP-PORT-OF-LOADING       PIC X(5).
           05  RATP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATP-VOYAGE-REF            PIC X(16).
           05  RATP-STATUS-CODE           PIC X(3).
           05  RATP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-CANCELLED-FLAG        PIC X.
           05  RATP-CREATED-BY            PIC X(12).
           05  RATP-PERIL-CODE            PIC X(4).
           05  RATP-BROKER-REF            PIC X(14).
           05  RATP-FILLER          PIC X(32).
