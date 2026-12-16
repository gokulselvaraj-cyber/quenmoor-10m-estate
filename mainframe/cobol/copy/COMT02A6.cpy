      * ==================================================================
      * COPYBOOK : COMT02A6 - NORDIC TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT02A6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(16).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-REMARKS               PIC X(120).
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-LIEN-FLAG             PIC X.
           05  COMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMT-PERIL-CODE            PIC X(4).
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-FILLER          PIC X(22).
