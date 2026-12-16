      * ==================================================================
      * COPYBOOK : SLIO047H - BALTIC OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO047H.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(16).
           05  SLIO-CANCELLED-FLAG        PIC X.
           05  SLIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIO-SURVEYOR-REF          PIC X(12).
           05  SLIO-BROKER-REF            PIC X(14).
           05  SLIO-LIEN-FLAG             PIC X.
           05  SLIO-VOYAGE-REF            PIC X(16).
           05  SLIO-SETTLEMENT-DATE       PIC 9(8).
           05  SLIO-SETTLEMENT-DATE-R REDEFINES SLIO-SETTLEMENT-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-STATUS-CODE           PIC X(3).
           05  SLIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIO-CREATED-BY            PIC X(12).
           05  SLIO-FILLER          PIC X(21).
