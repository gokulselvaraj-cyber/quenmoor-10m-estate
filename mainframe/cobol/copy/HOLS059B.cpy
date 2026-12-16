      * ==================================================================
      * COPYBOOK : HOLS059B - EMEA1STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS059B.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(12).
           05  HOLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLS-SETTLEMENT-DATE       PIC 9(8).
           05  HOLS-SETTLEMENT-DATE-R REDEFINES HOLS-SETTLEMENT-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLS-CREATED-BY            PIC X(12).
           05  HOLS-APPROVED-FLAG         PIC X.
           05  HOLS-COUNTRY-CODE          PIC X(2).
           05  HOLS-SURVEYOR-REF          PIC X(12).
           05  HOLS-CURRENCY-CODE         PIC X(3).
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-LIEN-FLAG             PIC X.
           05  HOLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLS-FILLER          PIC X(39).
