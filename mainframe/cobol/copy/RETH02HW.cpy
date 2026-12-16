      * ==================================================================
      * COPYBOOK : RETH02HW - NORDIC HULL RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETH02HW.
           05  RETH-REC-TYPE        PIC X(2).
           05  RETH-RETROCESSION-NO       PIC X(12).
           05  RETH-HULL-REF              PIC X(16).
           05  RETH-PERIL-CODE            PIC X(4).
           05  RETH-LINE-COUNT            PIC S9(9) COMP.
           05  RETH-SETTLEMENT-DATE       PIC 9(8).
           05  RETH-SETTLEMENT-DATE-R REDEFINES RETH-SETTLEMENT-DATE.
               10  RETH-YYYY  PIC 9(4).
               10  RETH-MM    PIC 99.
               10  RETH-DD    PIC 99.
           05  RETH-CARGO-CLASS           PIC X(4).
           05  RETH-LIEN-FLAG             PIC X.
           05  RETH-STATUS-CODE           PIC X(3).
           05  RETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETH-APPROVED-FLAG         PIC X.
           05  RETH-FILLER          PIC X(36).
