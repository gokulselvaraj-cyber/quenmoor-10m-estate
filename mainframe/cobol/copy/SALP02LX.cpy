      * ==================================================================
      * COPYBOOK : SALP02LX - NORDIC PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP02LX.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(12).
           05  SALP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-VOYAGE-REF            PIC X(16).
           05  SALP-CARGO-CLASS           PIC X(4).
           05  SALP-SETTLEMENT-DATE       PIC 9(8).
           05  SALP-SETTLEMENT-DATE-R REDEFINES SALP-SETTLEMENT-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALP-COUNTRY-CODE          PIC X(2).
           05  SALP-LINE-COUNT            PIC S9(9) COMP.
           05  SALP-VESSEL-NAME           PIC X(40).
           05  SALP-CANCELLED-FLAG        PIC X.
           05  SALP-CURRENCY-CODE         PIC X(3).
           05  SALP-FILLER          PIC X(37).
