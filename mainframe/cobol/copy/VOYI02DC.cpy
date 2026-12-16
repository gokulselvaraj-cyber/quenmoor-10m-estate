      * ==================================================================
      * COPYBOOK : VOYI02DC - NORDIC INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI02DC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYI-BROKER-REF            PIC X(14).
           05  VOYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYI-REMARKS               PIC X(120).
           05  VOYI-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYI-EFFECTIVE-DATE        PIC 9(8).
           05  VOYI-EFFECTIVE-DATE-R REDEFINES VOYI-EFFECTIVE-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-FILLER          PIC X(16).
