      * ==================================================================
      * COPYBOOK : RENS06NH - AMER1STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS06NH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(10).
           05  RENS-STATUS-CODE           PIC X(3).
           05  RENS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENS-CREATED-TS            PIC X(26).
           05  RENS-SETTLEMENT-DATE       PIC 9(8).
           05  RENS-SETTLEMENT-DATE-R REDEFINES RENS-SETTLEMENT-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-UPDATED-TS            PIC X(26).
           05  RENS-REMARKS               PIC X(120).
           05  RENS-PRIORITY              PIC S9(9) COMP.
           05  RENS-BROKER-REF            PIC X(14).
           05  RENS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENS-LINE-COUNT            PIC S9(9) COMP.
           05  RENS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENS-FILLER          PIC X(21).
