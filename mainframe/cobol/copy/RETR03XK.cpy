      * ==================================================================
      * COPYBOOK : RETR03XK - BALTIC REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR03XK.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(16).
           05  RETR-EFFECTIVE-DATE        PIC 9(8).
           05  RETR-EFFECTIVE-DATE-R REDEFINES RETR-EFFECTIVE-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-CREATED-BY            PIC X(12).
           05  RETR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETR-COUNTRY-CODE          PIC X(2).
           05  RETR-CREATED-TS            PIC X(26).
           05  RETR-BROKER-REF            PIC X(14).
           05  RETR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETR-FILLER          PIC X(24).
