      * ==================================================================
      * COPYBOOK : STAO01SX - AMER OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO01SX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(10).
           05  STAO-VOYAGE-REF            PIC X(16).
           05  STAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-PORT-OF-DISCHARGE     PIC X(5).
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-EXPIRY-DATE           PIC 9(8).
           05  STAO-EXPIRY-DATE-R REDEFINES STAO-EXPIRY-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-CONTACT-EMAIL         PIC X(80).
           05  STAO-COUNTRY-CODE          PIC X(2).
           05  STAO-FILLER          PIC X(25).
