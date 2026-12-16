      * ==================================================================
      * COPYBOOK : AUDR02T8 - IBERIA REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR02T8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-PRIORITY              PIC S9(9) COMP.
           05  AUDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDR-EXPIRY-DATE           PIC 9(8).
           05  AUDR-EXPIRY-DATE-R REDEFINES AUDR-EXPIRY-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-EFFECTIVE-DATE        PIC 9(8).
           05  AUDR-EFFECTIVE-DATE-R REDEFINES AUDR-EFFECTIVE-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDR-FILLER          PIC X(36).
