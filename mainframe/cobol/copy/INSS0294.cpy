      * ==================================================================
      * COPYBOOK : INSS0294 - NORDIC STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0294.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(32).
