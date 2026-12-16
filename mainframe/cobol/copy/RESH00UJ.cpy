      * ==================================================================
      * COPYBOOK : RESH00UJ - EMEA HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH00UJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(16).
           05  RESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESH-VESSEL-NAME           PIC X(40).
           05  RESH-CANCELLED-FLAG        PIC X.
           05  RESH-VOYAGE-REF            PIC X(16).
           05  RESH-PORT-OF-LOADING       PIC X(5).
           05  RESH-CARGO-CLASS           PIC X(4).
           05  RESH-PORT-OF-DISCHARGE     PIC X(5).
           05  RESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESH-FILLER          PIC X(35).
