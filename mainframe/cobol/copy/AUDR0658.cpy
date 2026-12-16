      * ==================================================================
      * COPYBOOK : AUDR0658 - AMER1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR0658.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(16).
           05  AUDR-EFFECTIVE-DATE        PIC 9(8).
           05  AUDR-EFFECTIVE-DATE-R REDEFINES AUDR-EFFECTIVE-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-UPDATED-TS            PIC X(26).
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-VOYAGE-REF            PIC X(16).
           05  AUDR-QUANTITY              PIC S9(9) COMP.
           05  AUDR-CANCELLED-FLAG        PIC X.
           05  AUDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDR-CREATED-TS            PIC X(26).
           05  AUDR-CONTACT-EMAIL         PIC X(80).
           05  AUDR-PERIL-CODE            PIC X(4).
           05  AUDR-FILLER          PIC X(36).
