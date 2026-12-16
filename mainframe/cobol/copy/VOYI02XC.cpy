      * ==================================================================
      * COPYBOOK : VOYI02XC - IBERIA INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI02XC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-INSURED-NAME          PIC X(60).
           05  VOYI-CURRENCY-CODE         PIC X(3).
           05  VOYI-LIEN-FLAG             PIC X.
           05  VOYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYI-EFFECTIVE-DATE        PIC 9(8).
           05  VOYI-EFFECTIVE-DATE-R REDEFINES VOYI-EFFECTIVE-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYI-CREATED-BY            PIC X(12).
           05  VOYI-FILLER          PIC X(16).
