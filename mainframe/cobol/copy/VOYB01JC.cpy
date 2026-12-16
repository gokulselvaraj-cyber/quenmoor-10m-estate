      * ==================================================================
      * COPYBOOK : VOYB01JC - APAC BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB01JC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(16).
           05  VOYB-PERIL-CODE            PIC X(4).
           05  VOYB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-EFFECTIVE-DATE        PIC 9(8).
           05  VOYB-EFFECTIVE-DATE-R REDEFINES VOYB-EFFECTIVE-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYB-CREATED-TS            PIC X(26).
           05  VOYB-SETTLEMENT-DATE       PIC 9(8).
           05  VOYB-SETTLEMENT-DATE-R REDEFINES VOYB-SETTLEMENT-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-PORT-OF-LOADING       PIC X(5).
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-CARGO-CLASS           PIC X(4).
           05  VOYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-FILLER          PIC X(16).
