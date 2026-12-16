      * ==================================================================
      * COPYBOOK : BORS02JX - NORDIC STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS02JX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(16).
           05  BORS-SURVEYOR-REF          PIC X(12).
           05  BORS-PERIL-CODE            PIC X(4).
           05  BORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-PORT-OF-DISCHARGE     PIC X(5).
           05  BORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORS-BROKER-REF            PIC X(14).
           05  BORS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORS-EFFECTIVE-DATE        PIC 9(8).
           05  BORS-EFFECTIVE-DATE-R REDEFINES BORS-EFFECTIVE-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-FILLER          PIC X(37).
