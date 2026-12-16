      * ==================================================================
      * COPYBOOK : RESI02LV - NORDIC INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI02LV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(12).
           05  RESI-EFFECTIVE-DATE        PIC 9(8).
           05  RESI-EFFECTIVE-DATE-R REDEFINES RESI-EFFECTIVE-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-CURRENCY-CODE         PIC X(3).
           05  RESI-QUANTITY              PIC S9(9) COMP.
           05  RESI-CREATED-TS            PIC X(26).
           05  RESI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-UPDATED-TS            PIC X(26).
           05  RESI-SURVEYOR-REF          PIC X(12).
           05  RESI-CARGO-CLASS           PIC X(4).
           05  RESI-SETTLEMENT-DATE       PIC 9(8).
           05  RESI-SETTLEMENT-DATE-R REDEFINES RESI-SETTLEMENT-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-LINE-COUNT            PIC S9(9) COMP.
           05  RESI-FILLER          PIC X(35).
