      * ==================================================================
      * COPYBOOK : RETH01XW - AMER HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH01XW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(12).
           05  RETH-APPROVED-FLAG         PIC X.
           05  RETH-LINE-COUNT            PIC S9(9) COMP.
           05  RETH-LIEN-FLAG             PIC X.
           05  RETH-STATUS-CODE           PIC X(3).
           05  RETH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETH-CREATED-TS            PIC X(26).
           05  RETH-COUNTRY-CODE          PIC X(2).
           05  RETH-EXPIRY-DATE           PIC 9(8).
           05  RETH-EXPIRY-DATE-R REDEFINES RETH-EXPIRY-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-CONTACT-EMAIL         PIC X(80).
           05  RETH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETH-UPDATED-TS            PIC X(26).
           05  RETH-CREATED-BY            PIC X(12).
           05  RETH-FILLER          PIC X(36).
