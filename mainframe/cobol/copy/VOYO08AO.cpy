      * ==================================================================
      * COPYBOOK : VOYO08AO - GULF1OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO08AO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(10).
           05  VOYO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYO-CURRENCY-CODE         PIC X(3).
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-PRIORITY              PIC S9(9) COMP.
           05  VOYO-EFFECTIVE-DATE        PIC 9(8).
           05  VOYO-EFFECTIVE-DATE-R REDEFINES VOYO-EFFECTIVE-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYO-PORT-OF-LOADING       PIC X(5).
           05  VOYO-CREATED-BY            PIC X(12).
           05  VOYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYO-INSURED-NAME          PIC X(60).
           05  VOYO-LIEN-FLAG             PIC X.
           05  VOYO-FILLER          PIC X(16).
