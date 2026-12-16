      * ==================================================================
      * COPYBOOK : INVP05NF - APAC1PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP05NF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(10).
           05  INVP-COUNTRY-CODE          PIC X(2).
           05  INVP-VOYAGE-REF            PIC X(16).
           05  INVP-VESSEL-NAME           PIC X(40).
           05  INVP-CANCELLED-FLAG        PIC X.
           05  INVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVP-LINE-COUNT            PIC S9(9) COMP.
           05  INVP-STATUS-CODE           PIC X(3).
           05  INVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVP-EFFECTIVE-DATE        PIC 9(8).
           05  INVP-EFFECTIVE-DATE-R REDEFINES INVP-EFFECTIVE-DATE.
               10  INVP-YYYY  PIC 9(4).
               10  INVP-MM    PIC 99.
               10  INVP-DD    PIC 99.
           05  INVP-INSURED-NAME          PIC X(60).
           05  INVP-UPDATED-TS            PIC X(26).
           05  INVP-APPROVED-FLAG         PIC X.
           05  INVP-FILLER          PIC X(19).
