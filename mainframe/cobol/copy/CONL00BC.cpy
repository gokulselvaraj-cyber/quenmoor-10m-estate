      * ==================================================================
      * COPYBOOK : CONL00BC - LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL00BC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-BROKER-REF            PIC X(14).
           05  CONL-APPROVED-FLAG         PIC X.
           05  CONL-CREATED-TS            PIC X(26).
           05  CONL-PRIORITY              PIC S9(9) COMP.
           05  CONL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONL-VOYAGE-REF            PIC X(16).
           05  CONL-INSURED-NAME          PIC X(60).
           05  CONL-EXPIRY-DATE           PIC 9(8).
           05  CONL-EXPIRY-DATE-R REDEFINES CONL-EXPIRY-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-CONTACT-EMAIL         PIC X(80).
           05  CONL-FILLER          PIC X(16).
