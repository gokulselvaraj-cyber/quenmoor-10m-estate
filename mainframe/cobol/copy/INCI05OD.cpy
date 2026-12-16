      * ==================================================================
      * COPYBOOK : INCI05OD - APAC1INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI05OD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(12).
           05  INCI-EXPIRY-DATE           PIC 9(8).
           05  INCI-EXPIRY-DATE-R REDEFINES INCI-EXPIRY-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-PORT-OF-DISCHARGE     PIC X(5).
           05  INCI-QUANTITY              PIC S9(9) COMP.
           05  INCI-SURVEYOR-REF          PIC X(12).
           05  INCI-UPDATED-TS            PIC X(26).
           05  INCI-FILLER          PIC X(29).
