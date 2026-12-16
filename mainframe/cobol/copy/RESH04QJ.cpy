      * ==================================================================
      * COPYBOOK : RESH04QJ - LEVANT HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH04QJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-INSURED-NAME          PIC X(60).
           05  RESH-CREATED-TS            PIC X(26).
           05  RESH-QUANTITY              PIC S9(9) COMP.
           05  RESH-PRIORITY              PIC S9(9) COMP.
           05  RESH-PERIL-CODE            PIC X(4).
           05  RESH-TREATY-REF            PIC X(12).
           05  RESH-BROKER-REF            PIC X(14).
           05  RESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESH-PORT-OF-DISCHARGE     PIC X(5).
           05  RESH-FILLER          PIC X(35).
