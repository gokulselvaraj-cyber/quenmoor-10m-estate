      * ==================================================================
      * COPYBOOK : CURC01JR - APAC CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC01JR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(12).
           05  CURC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-BROKER-REF            PIC X(14).
           05  CURC-PORT-OF-LOADING       PIC X(5).
           05  CURC-STATUS-CODE           PIC X(3).
           05  CURC-QUANTITY              PIC S9(9) COMP.
           05  CURC-VOYAGE-REF            PIC X(16).
           05  CURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURC-SETTLEMENT-DATE       PIC 9(8).
           05  CURC-SETTLEMENT-DATE-R REDEFINES CURC-SETTLEMENT-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-PRIORITY              PIC S9(9) COMP.
           05  CURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-FILLER          PIC X(31).
