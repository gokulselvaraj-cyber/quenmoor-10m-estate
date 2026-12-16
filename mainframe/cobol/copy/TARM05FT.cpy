      * ==================================================================
      * COPYBOOK : TARM05FT - EMEA1MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM05FT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-LINE-COUNT            PIC S9(9) COMP.
           05  TARM-EXPIRY-DATE           PIC 9(8).
           05  TARM-EXPIRY-DATE-R REDEFINES TARM-EXPIRY-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-INSURED-NAME          PIC X(60).
           05  TARM-PERIL-CODE            PIC X(4).
           05  TARM-STATUS-CODE           PIC X(3).
           05  TARM-APPROVED-FLAG         PIC X.
           05  TARM-PORT-OF-DISCHARGE     PIC X(5).
           05  TARM-FILLER          PIC X(33).
