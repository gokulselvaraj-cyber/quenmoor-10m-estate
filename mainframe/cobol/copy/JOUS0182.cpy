      * ==================================================================
      * COPYBOOK : JOUS0182 - APAC STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS0182.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-COUNTRY-CODE          PIC X(2).
           05  JOUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUS-PRIORITY              PIC S9(9) COMP.
           05  JOUS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-EFFECTIVE-DATE        PIC 9(8).
           05  JOUS-EFFECTIVE-DATE-R REDEFINES JOUS-EFFECTIVE-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-CREATED-BY            PIC X(12).
           05  JOUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUS-SETTLEMENT-DATE       PIC 9(8).
           05  JOUS-SETTLEMENT-DATE-R REDEFINES JOUS-SETTLEMENT-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-FILLER          PIC X(18).
