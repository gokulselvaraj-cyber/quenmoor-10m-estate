      * ==================================================================
      * COPYBOOK : REST00KJ - EMEA TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST00KJ.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-VOYAGE-REF            PIC X(16).
           05  REST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REST-PERIL-CODE            PIC X(4).
           05  REST-STATUS-CODE           PIC X(3).
           05  REST-INSURED-NAME          PIC X(60).
           05  REST-REMARKS               PIC X(120).
           05  REST-CREATED-TS            PIC X(26).
           05  REST-PORT-OF-DISCHARGE     PIC X(5).
           05  REST-SETTLEMENT-DATE       PIC 9(8).
           05  REST-SETTLEMENT-DATE-R REDEFINES REST-SETTLEMENT-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-FILLER          PIC X(35).
