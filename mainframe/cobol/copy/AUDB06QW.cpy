      * ==================================================================
      * COPYBOOK : AUDB06QW - NORDIC1BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB06QW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(16).
           05  AUDB-CANCELLED-FLAG        PIC X.
           05  AUDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDB-SETTLEMENT-DATE       PIC 9(8).
           05  AUDB-SETTLEMENT-DATE-R REDEFINES AUDB-SETTLEMENT-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-INSURED-NAME          PIC X(60).
           05  AUDB-PORT-OF-LOADING       PIC X(5).
           05  AUDB-CURRENCY-CODE         PIC X(3).
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-EFFECTIVE-DATE        PIC 9(8).
           05  AUDB-EFFECTIVE-DATE-R REDEFINES AUDB-EFFECTIVE-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-FILLER          PIC X(24).
