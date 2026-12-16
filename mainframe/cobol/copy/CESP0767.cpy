      * ==================================================================
      * COPYBOOK : CESP0767 - NORDIC1PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP0767.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(10).
           05  CESP-SETTLEMENT-DATE       PIC 9(8).
           05  CESP-SETTLEMENT-DATE-R REDEFINES CESP-SETTLEMENT-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESP-REMARKS               PIC X(120).
           05  CESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESP-SURVEYOR-REF          PIC X(12).
           05  CESP-VOYAGE-REF            PIC X(16).
           05  CESP-CREATED-TS            PIC X(26).
           05  CESP-CURRENCY-CODE         PIC X(3).
           05  CESP-TREATY-REF            PIC X(12).
           05  CESP-FILLER          PIC X(23).
