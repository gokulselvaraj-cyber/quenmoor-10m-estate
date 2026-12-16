      * ==================================================================
      * COPYBOOK : TRES035K - IBERIA STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES035K.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(10).
           05  TRES-QUANTITY              PIC S9(9) COMP.
           05  TRES-COUNTRY-CODE          PIC X(2).
           05  TRES-SETTLEMENT-DATE       PIC 9(8).
           05  TRES-SETTLEMENT-DATE-R REDEFINES TRES-SETTLEMENT-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRES-SURVEYOR-REF          PIC X(12).
           05  TRES-CARGO-CLASS           PIC X(4).
           05  TRES-FILLER          PIC X(24).
