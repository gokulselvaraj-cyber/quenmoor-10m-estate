      * ==================================================================
      * COPYBOOK : CURT06VF - NORDIC1TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT06VF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-CONTACT-EMAIL         PIC X(80).
           05  CURT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURT-INSURED-NAME          PIC X(60).
           05  CURT-SURVEYOR-REF          PIC X(12).
           05  CURT-SETTLEMENT-DATE       PIC 9(8).
           05  CURT-SETTLEMENT-DATE-R REDEFINES CURT-SETTLEMENT-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-CARGO-CLASS           PIC X(4).
           05  CURT-UPDATED-TS            PIC X(26).
           05  CURT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURT-VOYAGE-REF            PIC X(16).
           05  CURT-CREATED-TS            PIC X(26).
           05  CURT-FILLER          PIC X(19).
