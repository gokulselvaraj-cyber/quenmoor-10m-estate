      * ==================================================================
      * COPYBOOK : VOYM00NO - EMEA MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM00NO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(10).
           05  VOYM-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-SETTLEMENT-DATE       PIC 9(8).
           05  VOYM-SETTLEMENT-DATE-R REDEFINES VOYM-SETTLEMENT-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYM-EFFECTIVE-DATE        PIC 9(8).
           05  VOYM-EFFECTIVE-DATE-R REDEFINES VOYM-EFFECTIVE-DATE.
               10  VOYM-YYYY  PIC 9(4).
               10  VOYM-MM    PIC 99.
               10  VOYM-DD    PIC 99.
           05  VOYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-APPROVED-FLAG         PIC X.
           05  VOYM-CREATED-TS            PIC X(26).
           05  VOYM-FILLER          PIC X(28).
