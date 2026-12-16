      * ==================================================================
      * COPYBOOK : INSS0663 - AMER1STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0663.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-VOYAGE-REF            PIC X(16).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-FILLER          PIC X(19).
