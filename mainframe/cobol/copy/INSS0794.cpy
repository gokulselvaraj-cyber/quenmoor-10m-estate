      * ==================================================================
      * COPYBOOK : INSS0794 - IBERIA1STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0794.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-REMARKS               PIC X(120).
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-FILLER          PIC X(32).
