      * ==================================================================
      * COPYBOOK : RENB057T - EMEA1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB057T.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-TREATY-REF            PIC X(12).
           05  RENB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENB-VOYAGE-REF            PIC X(16).
           05  RENB-CURRENCY-CODE         PIC X(3).
           05  RENB-CANCELLED-FLAG        PIC X.
           05  RENB-EFFECTIVE-DATE        PIC 9(8).
           05  RENB-EFFECTIVE-DATE-R REDEFINES RENB-EFFECTIVE-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-FILLER          PIC X(33).
