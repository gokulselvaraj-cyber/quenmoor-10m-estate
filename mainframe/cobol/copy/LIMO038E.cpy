      * ==================================================================
      * COPYBOOK : LIMO038E - IBERIA OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO038E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(10).
           05  LIMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMO-EFFECTIVE-DATE        PIC 9(8).
           05  LIMO-EFFECTIVE-DATE-R REDEFINES LIMO-EFFECTIVE-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-EXPIRY-DATE           PIC 9(8).
           05  LIMO-EXPIRY-DATE-R REDEFINES LIMO-EXPIRY-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-FILLER          PIC X(30).
