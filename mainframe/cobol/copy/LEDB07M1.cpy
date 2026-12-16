      * ==================================================================
      * COPYBOOK : LEDB07M1 - IBERIA1BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB07M1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(16).
           05  LEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDB-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDB-QUANTITY              PIC S9(9) COMP.
           05  LEDB-VESSEL-NAME           PIC X(40).
           05  LEDB-EFFECTIVE-DATE        PIC 9(8).
           05  LEDB-EFFECTIVE-DATE-R REDEFINES LEDB-EFFECTIVE-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDB-CREATED-BY            PIC X(12).
           05  LEDB-FILLER          PIC X(17).
