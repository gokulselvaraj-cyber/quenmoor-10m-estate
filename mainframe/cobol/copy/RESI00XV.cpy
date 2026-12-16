      * ==================================================================
      * COPYBOOK : RESI00XV - EMEA INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI00XV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(10).
           05  RESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-CARGO-CLASS           PIC X(4).
           05  RESI-SETTLEMENT-DATE       PIC 9(8).
           05  RESI-SETTLEMENT-DATE-R REDEFINES RESI-SETTLEMENT-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-VOYAGE-REF            PIC X(16).
           05  RESI-PERIL-CODE            PIC X(4).
           05  RESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESI-REMARKS               PIC X(120).
           05  RESI-CONTACT-EMAIL         PIC X(80).
           05  RESI-FILLER          PIC X(35).
