      * ==================================================================
      * COPYBOOK : RETR001K - REINSURANCE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETR001K.
           05  RETR-REC-TYPE        PIC X(2).
           05  RETR-RETROCESSION-NO       PIC X(12).
           05  RETR-REINSURANCE-REF       PIC X(16).
           05  RETR-INSURED-NAME          PIC X(60).
           05  RETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETR-TREATY-REF            PIC X(12).
           05  RETR-BROKER-REF            PIC X(14).
           05  RETR-LIEN-FLAG             PIC X.
           05  RETR-COUNTRY-CODE          PIC X(2).
           05  RETR-UPDATED-TS            PIC X(26).
           05  RETR-EXPIRY-DATE           PIC 9(8).
           05  RETR-EXPIRY-DATE-R REDEFINES RETR-EXPIRY-DATE.
               10  RETR-YYYY  PIC 9(4).
               10  RETR-MM    PIC 99.
               10  RETR-DD    PIC 99.
           05  RETR-QUANTITY              PIC S9(9) COMP.
           05  RETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETR-VOYAGE-REF            PIC X(16).
           05  RETR-FILLER          PIC X(24).
