      * ==================================================================
      * COPYBOOK : RENM0605 - APAC1MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM0605.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(10).
           05  RENM-BROKER-REF            PIC X(14).
           05  RENM-LINE-COUNT            PIC S9(9) COMP.
           05  RENM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENM-EFFECTIVE-DATE        PIC 9(8).
           05  RENM-EFFECTIVE-DATE-R REDEFINES RENM-EFFECTIVE-DATE.
               10  RENM-YYYY  PIC 9(4).
               10  RENM-MM    PIC 99.
               10  RENM-DD    PIC 99.
           05  RENM-CANCELLED-FLAG        PIC X.
           05  RENM-CURRENCY-CODE         PIC X(3).
           05  RENM-PORT-OF-LOADING       PIC X(5).
           05  RENM-FILLER          PIC X(21).
