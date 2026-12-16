      * ==================================================================
      * COPYBOOK : BORT088X - GULF1TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT088X.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(10).
           05  BORT-UPDATED-TS            PIC X(26).
           05  BORT-PORT-OF-DISCHARGE     PIC X(5).
           05  BORT-SETTLEMENT-DATE       PIC 9(8).
           05  BORT-SETTLEMENT-DATE-R REDEFINES BORT-SETTLEMENT-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-PRIORITY              PIC S9(9) COMP.
           05  BORT-VOYAGE-REF            PIC X(16).
           05  BORT-INSURED-NAME          PIC X(60).
           05  BORT-EFFECTIVE-DATE        PIC 9(8).
           05  BORT-EFFECTIVE-DATE-R REDEFINES BORT-EFFECTIVE-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-FILLER          PIC X(25).
