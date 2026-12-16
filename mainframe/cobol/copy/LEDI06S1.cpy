      * ==================================================================
      * COPYBOOK : LEDI06S1 - NORDIC1INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI06S1.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(16).
           05  LEDI-SETTLEMENT-DATE       PIC 9(8).
           05  LEDI-SETTLEMENT-DATE-R REDEFINES LEDI-SETTLEMENT-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-APPROVED-FLAG         PIC X.
           05  LEDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDI-EXPIRY-DATE           PIC 9(8).
           05  LEDI-EXPIRY-DATE-R REDEFINES LEDI-EXPIRY-DATE.
               10  LEDI-YYYY  PIC 9(4).
               10  LEDI-MM    PIC 99.
               10  LEDI-DD    PIC 99.
           05  LEDI-PRIORITY              PIC S9(9) COMP.
           05  LEDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-LINE-COUNT            PIC S9(9) COMP.
           05  LEDI-CREATED-BY            PIC X(12).
           05  LEDI-CONTACT-EMAIL         PIC X(80).
           05  LEDI-FILLER          PIC X(17).
