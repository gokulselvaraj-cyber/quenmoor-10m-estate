      * ==================================================================
      * COPYBOOK : REFO01VV - AMER OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO01VV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(12).
           05  REFO-PORT-OF-DISCHARGE     PIC X(5).
           05  REFO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFO-CREATED-TS            PIC X(26).
           05  REFO-BROKER-REF            PIC X(14).
           05  REFO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFO-PRIORITY              PIC S9(9) COMP.
           05  REFO-SURVEYOR-REF          PIC X(12).
           05  REFO-FILLER          PIC X(35).
