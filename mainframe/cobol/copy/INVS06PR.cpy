      * ==================================================================
      * COPYBOOK : INVS06PR - NORDIC1STORAGE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVS06PR.
           05  INVS-REC-TYPE        PIC X(2).
           05  INVS-INVOICE-NO            PIC X(12).
           05  INVS-STORAGE-REF           PIC X(12).
           05  INVS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVS-PORT-OF-LOADING       PIC X(5).
           05  INVS-CREATED-BY            PIC X(12).
           05  INVS-EFFECTIVE-DATE        PIC 9(8).
           05  INVS-EFFECTIVE-DATE-R REDEFINES INVS-EFFECTIVE-DATE.
               10  INVS-YYYY  PIC 9(4).
               10  INVS-MM    PIC 99.
               10  INVS-DD    PIC 99.
           05  INVS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVS-CREATED-TS            PIC X(26).
           05  INVS-INSURED-NAME          PIC X(60).
           05  INVS-APPROVED-FLAG         PIC X.
           05  INVS-FILLER          PIC X(31).
