      * ==================================================================
      * COPYBOOK : COMT03Y6 - BALTIC TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT03Y6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(16).
           05  COMT-COUNTRY-CODE          PIC X(2).
           05  COMT-SETTLEMENT-DATE       PIC 9(8).
           05  COMT-SETTLEMENT-DATE-R REDEFINES COMT-SETTLEMENT-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-PERIL-CODE            PIC X(4).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-PORT-OF-DISCHARGE     PIC X(5).
           05  COMT-LIEN-FLAG             PIC X.
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-FILLER          PIC X(22).
