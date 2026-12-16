      * ==================================================================
      * COPYBOOK : VOYF0250 - AMER FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF0250.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(16).
           05  VOYF-CURRENCY-CODE         PIC X(3).
           05  VOYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYF-VESSEL-NAME           PIC X(40).
           05  VOYF-CARGO-CLASS           PIC X(4).
           05  VOYF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYF-COUNTRY-CODE          PIC X(2).
           05  VOYF-EFFECTIVE-DATE        PIC 9(8).
           05  VOYF-EFFECTIVE-DATE-R REDEFINES VOYF-EFFECTIVE-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-FILLER          PIC X(28).
