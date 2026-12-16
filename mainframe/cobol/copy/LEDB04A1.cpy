      * ==================================================================
      * COPYBOOK : LEDB04A1 - BALTIC BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB04A1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(12).
           05  LEDB-SETTLEMENT-DATE       PIC 9(8).
           05  LEDB-SETTLEMENT-DATE-R REDEFINES LEDB-SETTLEMENT-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-STATUS-CODE           PIC X(3).
           05  LEDB-REMARKS               PIC X(120).
           05  LEDB-UPDATED-TS            PIC X(26).
           05  LEDB-VOYAGE-REF            PIC X(16).
           05  LEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDB-SURVEYOR-REF          PIC X(12).
           05  LEDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDB-PRIORITY              PIC S9(9) COMP.
           05  LEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDB-FILLER          PIC X(17).
