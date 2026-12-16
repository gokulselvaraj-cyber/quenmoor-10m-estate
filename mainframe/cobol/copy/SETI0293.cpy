      * ==================================================================
      * COPYBOOK : SETI0293 - NORDIC INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0293.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(10).
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-LIEN-FLAG             PIC X.
           05  SETI-EFFECTIVE-DATE        PIC 9(8).
           05  SETI-EFFECTIVE-DATE-R REDEFINES SETI-EFFECTIVE-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-PERIL-CODE            PIC X(4).
           05  SETI-LINE-COUNT            PIC S9(9) COMP.
           05  SETI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-VOYAGE-REF            PIC X(16).
           05  SETI-REMARKS               PIC X(120).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-FILLER          PIC X(31).
