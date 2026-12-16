      * ==================================================================
      * COPYBOOK : RENO00B5 - OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO00B5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(12).
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-CREATED-BY            PIC X(12).
           05  RENO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-EXPIRY-DATE           PIC 9(8).
           05  RENO-EXPIRY-DATE-R REDEFINES RENO-EXPIRY-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENO-LINE-COUNT            PIC S9(9) COMP.
           05  RENO-PORT-OF-LOADING       PIC X(5).
           05  RENO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENO-EFFECTIVE-DATE        PIC 9(8).
           05  RENO-EFFECTIVE-DATE-R REDEFINES RENO-EFFECTIVE-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-FILLER          PIC X(33).
