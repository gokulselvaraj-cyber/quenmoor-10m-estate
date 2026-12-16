      * ==================================================================
      * COPYBOOK : LEDI00O1 - EMEA INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI00O1.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(10).
           05  LEDI-APPROVED-FLAG         PIC X.
           05  LEDI-PERIL-CODE            PIC X(4).
           05  LEDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDI-INSURED-NAME          PIC X(60).
           05  LEDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-REMARKS               PIC X(120).
           05  LEDI-EXPIRY-DATE           PIC 9(8).
           05  LEDI-EXPIRY-DATE-R REDEFINES LEDI-EXPIRY-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-FILLER          PIC X(17).
