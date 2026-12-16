      * ==================================================================
      * COPYBOOK : RENO04R5 - LEVANT OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO04R5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(16).
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-COUNTRY-CODE          PIC X(2).
           05  RENO-REMARKS               PIC X(120).
           05  RENO-PERIL-CODE            PIC X(4).
           05  RENO-EXPIRY-DATE           PIC 9(8).
           05  RENO-EXPIRY-DATE-R REDEFINES RENO-EXPIRY-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-PORT-OF-DISCHARGE     PIC X(5).
           05  RENO-LINE-COUNT            PIC S9(9) COMP.
           05  RENO-CREATED-BY            PIC X(12).
           05  RENO-CARGO-CLASS           PIC X(4).
           05  RENO-QUANTITY              PIC S9(9) COMP.
           05  RENO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-FILLER          PIC X(33).
