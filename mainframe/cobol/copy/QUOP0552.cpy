      * ==================================================================
      * COPYBOOK : QUOP0552 - EMEA1PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP0552.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(12).
           05  QUOP-VOYAGE-REF            PIC X(16).
           05  QUOP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOP-UPDATED-TS            PIC X(26).
           05  QUOP-CREATED-TS            PIC X(26).
           05  QUOP-EXPIRY-DATE           PIC 9(8).
           05  QUOP-EXPIRY-DATE-R REDEFINES QUOP-EXPIRY-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-TREATY-REF            PIC X(12).
           05  QUOP-CREATED-BY            PIC X(12).
           05  QUOP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOP-PRIORITY              PIC S9(9) COMP.
           05  QUOP-FILLER          PIC X(30).
