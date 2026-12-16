      * ==================================================================
      * COPYBOOK : VOYF07P0 - IBERIA1FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF07P0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(12).
           05  VOYF-STATUS-CODE           PIC X(3).
           05  VOYF-CREATED-BY            PIC X(12).
           05  VOYF-COUNTRY-CODE          PIC X(2).
           05  VOYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYF-PERIL-CODE            PIC X(4).
           05  VOYF-EXPIRY-DATE           PIC 9(8).
           05  VOYF-EXPIRY-DATE-R REDEFINES VOYF-EXPIRY-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYF-EFFECTIVE-DATE        PIC 9(8).
           05  VOYF-EFFECTIVE-DATE-R REDEFINES VOYF-EFFECTIVE-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-FILLER          PIC X(28).
