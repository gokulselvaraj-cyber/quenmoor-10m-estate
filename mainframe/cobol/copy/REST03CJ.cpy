      * ==================================================================
      * COPYBOOK : REST03CJ - GULF TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST03CJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-LIEN-FLAG             PIC X.
           05  REST-PORT-OF-DISCHARGE     PIC X(5).
           05  REST-BROKER-REF            PIC X(14).
           05  REST-CURRENCY-CODE         PIC X(3).
           05  REST-EFFECTIVE-DATE        PIC 9(8).
           05  REST-EFFECTIVE-DATE-R REDEFINES REST-EFFECTIVE-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-SETTLEMENT-DATE       PIC 9(8).
           05  REST-SETTLEMENT-DATE-R REDEFINES REST-SETTLEMENT-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-CANCELLED-FLAG        PIC X.
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-FILLER          PIC X(35).
