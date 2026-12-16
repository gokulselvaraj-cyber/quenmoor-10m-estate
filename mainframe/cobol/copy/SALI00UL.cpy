      * ==================================================================
      * COPYBOOK : SALI00UL - EMEA INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI00UL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-PORT-OF-DISCHARGE     PIC X(5).
           05  SALI-CREATED-TS            PIC X(26).
           05  SALI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALI-EFFECTIVE-DATE        PIC 9(8).
           05  SALI-EFFECTIVE-DATE-R REDEFINES SALI-EFFECTIVE-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALI-VESSEL-NAME           PIC X(40).
           05  SALI-INSURED-NAME          PIC X(60).
           05  SALI-CREATED-BY            PIC X(12).
           05  SALI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-BROKER-REF            PIC X(14).
           05  SALI-FILLER          PIC X(37).
