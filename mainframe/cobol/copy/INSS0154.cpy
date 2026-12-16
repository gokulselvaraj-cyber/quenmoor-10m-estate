      * ==================================================================
      * COPYBOOK : INSS0154 - APAC STORAGE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0154.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSTALMENT-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-EXPIRY-DATE           PIC 9(8).
           05  INSS-EXPIRY-DATE-R REDEFINES INSS-EXPIRY-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-STATUS-CODE           PIC X(3).
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(32).
