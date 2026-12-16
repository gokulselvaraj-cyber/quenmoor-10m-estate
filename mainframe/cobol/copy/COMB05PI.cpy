      * ==================================================================
      * COPYBOOK : COMB05PI - APAC1BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB05PI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(12).
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-REMARKS               PIC X(120).
           05  COMB-PRIORITY              PIC S9(9) COMP.
           05  COMB-UPDATED-TS            PIC X(26).
           05  COMB-LINE-COUNT            PIC S9(9) COMP.
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-VOYAGE-REF            PIC X(16).
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-CONTACT-EMAIL         PIC X(80).
           05  COMB-LIEN-FLAG             PIC X.
           05  COMB-APPROVED-FLAG         PIC X.
           05  COMB-EXPIRY-DATE           PIC 9(8).
           05  COMB-EXPIRY-DATE-R REDEFINES COMB-EXPIRY-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-FILLER          PIC X(22).
