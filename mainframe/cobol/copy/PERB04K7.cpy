      * ==================================================================
      * COPYBOOK : PERB04K7 - LEVANT BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB04K7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(16).
           05  PERB-INSURED-NAME          PIC X(60).
           05  PERB-CANCELLED-FLAG        PIC X.
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-EXPIRY-DATE           PIC 9(8).
           05  PERB-EXPIRY-DATE-R REDEFINES PERB-EXPIRY-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-PERIL-CODE            PIC X(4).
           05  PERB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERB-PORT-OF-LOADING       PIC X(5).
           05  PERB-UPDATED-TS            PIC X(26).
           05  PERB-FILLER          PIC X(23).
