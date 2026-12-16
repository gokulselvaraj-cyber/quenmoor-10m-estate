      * ==================================================================
      * COPYBOOK : AUDI00CW - INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI00CW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(16).
           05  AUDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDI-COUNTRY-CODE          PIC X(2).
           05  AUDI-LINE-COUNT            PIC S9(9) COMP.
           05  AUDI-QUANTITY              PIC S9(9) COMP.
           05  AUDI-EFFECTIVE-DATE        PIC 9(8).
           05  AUDI-EFFECTIVE-DATE-R REDEFINES AUDI-EFFECTIVE-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDI-INSURED-NAME          PIC X(60).
           05  AUDI-CREATED-TS            PIC X(26).
           05  AUDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDI-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDI-FILLER          PIC X(24).
