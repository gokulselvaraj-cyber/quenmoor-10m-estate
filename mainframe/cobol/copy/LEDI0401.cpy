      * ==================================================================
      * COPYBOOK : LEDI0401 - BALTIC INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI0401.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(12).
           05  LEDI-CREATED-TS            PIC X(26).
           05  LEDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-REMARKS               PIC X(120).
           05  LEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDI-SURVEYOR-REF          PIC X(12).
           05  LEDI-EFFECTIVE-DATE        PIC 9(8).
           05  LEDI-EFFECTIVE-DATE-R REDEFINES LEDI-EFFECTIVE-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-INSURED-NAME          PIC X(60).
           05  LEDI-FILLER          PIC X(17).
