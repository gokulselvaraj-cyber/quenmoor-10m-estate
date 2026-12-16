      * ==================================================================
      * COPYBOOK : WARS07HN - IBERIA1STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS07HN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(16).
           05  WARS-BROKER-REF            PIC X(14).
           05  WARS-PRIORITY              PIC S9(9) COMP.
           05  WARS-QUANTITY              PIC S9(9) COMP.
           05  WARS-EFFECTIVE-DATE        PIC 9(8).
           05  WARS-EFFECTIVE-DATE-R REDEFINES WARS-EFFECTIVE-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-CARGO-CLASS           PIC X(4).
           05  WARS-PERIL-CODE            PIC X(4).
           05  WARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARS-FILLER          PIC X(27).
