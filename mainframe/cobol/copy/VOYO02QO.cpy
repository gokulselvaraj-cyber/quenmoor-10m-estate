      * ==================================================================
      * COPYBOOK : VOYO02QO - NORDIC OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO02QO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(10).
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-CARGO-CLASS           PIC X(4).
           05  VOYO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYO-EXPIRY-DATE           PIC 9(8).
           05  VOYO-EXPIRY-DATE-R REDEFINES VOYO-EXPIRY-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-FILLER          PIC X(16).
