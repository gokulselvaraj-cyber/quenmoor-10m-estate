      * ==================================================================
      * COPYBOOK : VESS05PD - APAC1STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS05PD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(10).
           05  VESS-PORT-OF-LOADING       PIC X(5).
           05  VESS-PORT-OF-DISCHARGE     PIC X(5).
           05  VESS-UPDATED-TS            PIC X(26).
           05  VESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESS-PRIORITY              PIC S9(9) COMP.
           05  VESS-SURVEYOR-REF          PIC X(12).
           05  VESS-COUNTRY-CODE          PIC X(2).
           05  VESS-SETTLEMENT-DATE       PIC 9(8).
           05  VESS-SETTLEMENT-DATE-R REDEFINES VESS-SETTLEMENT-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-FILLER          PIC X(17).
