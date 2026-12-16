      * ==================================================================
      * COPYBOOK : JOUS00O2 - EMEA STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS00O2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-VESSEL-NAME           PIC X(40).
           05  JOUS-PRIORITY              PIC S9(9) COMP.
           05  JOUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-INSURED-NAME          PIC X(60).
           05  JOUS-VOYAGE-REF            PIC X(16).
           05  JOUS-SETTLEMENT-DATE       PIC 9(8).
           05  JOUS-SETTLEMENT-DATE-R REDEFINES JOUS-SETTLEMENT-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-EFFECTIVE-DATE        PIC 9(8).
           05  JOUS-EFFECTIVE-DATE-R REDEFINES JOUS-EFFECTIVE-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-CARGO-CLASS           PIC X(4).
           05  JOUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUS-FILLER          PIC X(18).
