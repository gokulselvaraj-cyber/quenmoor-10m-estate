      * ==================================================================
      * COPYBOOK : COMO04OU - LEVANT OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO04OU.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-PORT-OF-DISCHARGE     PIC X(5).
           05  COMO-INSURED-NAME          PIC X(60).
           05  COMO-BROKER-REF            PIC X(14).
           05  COMO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMO-PORT-OF-LOADING       PIC X(5).
           05  COMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMO-UPDATED-TS            PIC X(26).
           05  COMO-FILLER          PIC X(22).
