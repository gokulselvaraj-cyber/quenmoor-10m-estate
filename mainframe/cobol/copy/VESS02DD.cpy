      * ==================================================================
      * COPYBOOK : VESS02DD - NORDIC STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS02DD.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(16).
           05  VESS-REMARKS               PIC X(120).
           05  VESS-QUANTITY              PIC S9(9) COMP.
           05  VESS-VOYAGE-REF            PIC X(16).
           05  VESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESS-BROKER-REF            PIC X(14).
           05  VESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESS-EFFECTIVE-DATE        PIC 9(8).
           05  VESS-EFFECTIVE-DATE-R REDEFINES VESS-EFFECTIVE-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-SURVEYOR-REF          PIC X(12).
           05  VESS-CREATED-TS            PIC X(26).
           05  VESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESS-FILLER          PIC X(17).
