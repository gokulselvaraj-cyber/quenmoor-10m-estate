      * ==================================================================
      * COPYBOOK : RATH04VS - LEVANT HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH04VS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(12).
           05  RATH-CARGO-CLASS           PIC X(4).
           05  RATH-PRIORITY              PIC S9(9) COMP.
           05  RATH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-VOYAGE-REF            PIC X(16).
           05  RATH-INSURED-NAME          PIC X(60).
           05  RATH-PORT-OF-DISCHARGE     PIC X(5).
           05  RATH-EFFECTIVE-DATE        PIC 9(8).
           05  RATH-EFFECTIVE-DATE-R REDEFINES RATH-EFFECTIVE-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-FILLER          PIC X(32).
