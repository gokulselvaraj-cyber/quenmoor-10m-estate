      * ==================================================================
      * COPYBOOK : INVL05P3 - APAC1LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL05P3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(12).
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVL-PORT-OF-LOADING       PIC X(5).
           05  INVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-EFFECTIVE-DATE        PIC 9(8).
           05  INVL-EFFECTIVE-DATE-R REDEFINES INVL-EFFECTIVE-DATE.
               10  INVL-YYYY  PIC 9(4).
               10  INVL-MM    PIC 99.
               10  INVL-DD    PIC 99.
           05  INVL-LINE-COUNT            PIC S9(9) COMP.
           05  INVL-CREATED-BY            PIC X(12).
           05  INVL-BROKER-REF            PIC X(14).
           05  INVL-FILLER          PIC X(31).
