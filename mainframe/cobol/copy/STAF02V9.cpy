      * ==================================================================
      * COPYBOOK : STAF02V9 - IBERIA FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF02V9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(16).
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-EFFECTIVE-DATE        PIC 9(8).
           05  STAF-EFFECTIVE-DATE-R REDEFINES STAF-EFFECTIVE-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-INSURED-NAME          PIC X(60).
           05  STAF-SETTLEMENT-DATE       PIC 9(8).
           05  STAF-SETTLEMENT-DATE-R REDEFINES STAF-SETTLEMENT-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-CURRENCY-CODE         PIC X(3).
           05  STAF-PORT-OF-LOADING       PIC X(5).
           05  STAF-EXPIRY-DATE           PIC 9(8).
           05  STAF-EXPIRY-DATE-R REDEFINES STAF-EXPIRY-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-PORT-OF-DISCHARGE     PIC X(5).
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-FILLER          PIC X(37).
