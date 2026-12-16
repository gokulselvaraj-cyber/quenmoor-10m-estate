      * ==================================================================
      * COPYBOOK : EXCB04RF - LEVANT BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB04RF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(12).
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-EXPIRY-DATE           PIC 9(8).
           05  EXCB-EXPIRY-DATE-R REDEFINES EXCB-EXPIRY-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-INSURED-NAME          PIC X(60).
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-PORT-OF-LOADING       PIC X(5).
           05  EXCB-CREATED-TS            PIC X(26).
           05  EXCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-FILLER          PIC X(19).
