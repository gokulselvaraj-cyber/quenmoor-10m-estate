      * ==================================================================
      * COPYBOOK : SLIO00BH - OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO00BH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(16).
           05  SLIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIO-LINE-COUNT            PIC S9(9) COMP.
           05  SLIO-SETTLEMENT-DATE       PIC 9(8).
           05  SLIO-SETTLEMENT-DATE-R REDEFINES SLIO-SETTLEMENT-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-VESSEL-NAME           PIC X(40).
           05  SLIO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIO-STATUS-CODE           PIC X(3).
           05  SLIO-CREATED-TS            PIC X(26).
           05  SLIO-PERIL-CODE            PIC X(4).
           05  SLIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIO-EFFECTIVE-DATE        PIC 9(8).
           05  SLIO-EFFECTIVE-DATE-R REDEFINES SLIO-EFFECTIVE-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-FILLER          PIC X(21).
