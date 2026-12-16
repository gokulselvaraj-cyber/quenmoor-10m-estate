      * ==================================================================
      * COPYBOOK : TRET02QK - NORDIC TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET02QK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(12).
           05  TRET-EXPIRY-DATE           PIC 9(8).
           05  TRET-EXPIRY-DATE-R REDEFINES TRET-EXPIRY-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-CURRENCY-CODE         PIC X(3).
           05  TRET-LINE-COUNT            PIC S9(9) COMP.
           05  TRET-QUANTITY              PIC S9(9) COMP.
           05  TRET-CANCELLED-FLAG        PIC X.
           05  TRET-UPDATED-TS            PIC X(26).
           05  TRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRET-VOYAGE-REF            PIC X(16).
           05  TRET-FILLER          PIC X(36).
