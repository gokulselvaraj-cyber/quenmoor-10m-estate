      * ==================================================================
      * COPYBOOK : CONL01IA - APAC LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL01IA.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONL-QUANTITY              PIC S9(9) COMP.
           05  CONL-LIEN-FLAG             PIC X.
           05  CONL-COUNTRY-CODE          PIC X(2).
           05  CONL-PRIORITY              PIC S9(9) COMP.
           05  CONL-CURRENCY-CODE         PIC X(3).
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-PORT-OF-LOADING       PIC X(5).
           05  CONL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONL-SETTLEMENT-DATE       PIC 9(8).
           05  CONL-SETTLEMENT-DATE-R REDEFINES CONL-SETTLEMENT-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-FILLER          PIC X(26).
