      * ==================================================================
      * COPYBOOK : RENS03VH - GULF STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS03VH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(16).
           05  RENS-REMARKS               PIC X(120).
           05  RENS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENS-EXPIRY-DATE           PIC 9(8).
           05  RENS-EXPIRY-DATE-R REDEFINES RENS-EXPIRY-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENS-CURRENCY-CODE         PIC X(3).
           05  RENS-VOYAGE-REF            PIC X(16).
           05  RENS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENS-FILLER          PIC X(21).
