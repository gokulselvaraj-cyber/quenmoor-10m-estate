      * ==================================================================
      * COPYBOOK : INSL054G - EMEA1LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL054G.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-SETTLEMENT-DATE       PIC 9(8).
           05  INSL-SETTLEMENT-DATE-R REDEFINES INSL-SETTLEMENT-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-FILLER          PIC X(32).
