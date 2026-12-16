      * ==================================================================
      * COPYBOOK : INVP07VF - GULF1PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP07VF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(10).
           05  INVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVP-EXPIRY-DATE           PIC 9(8).
           05  INVP-EXPIRY-DATE-R REDEFINES INVP-EXPIRY-DATE.
               10  INVP-YYYY  PIC 9(4).
               10  INVP-MM    PIC 99.
               10  INVP-DD    PIC 99.
           05  INVP-VOYAGE-REF            PIC X(16).
           05  INVP-TREATY-REF            PIC X(12).
           05  INVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVP-EFFECTIVE-DATE        PIC 9(8).
           05  INVP-EFFECTIVE-DATE-R REDEFINES INVP-EFFECTIVE-DATE.
               10  INVP-YYYY  PIC 9(4).
               10  INVP-MM    PIC 99.
               10  INVP-DD    PIC 99.
           05  INVP-FILLER          PIC X(19).
