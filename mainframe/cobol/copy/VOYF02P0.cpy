      * ==================================================================
      * COPYBOOK : VOYF02P0 - NORDIC FLEET VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYF02P0.
           05  VOYF-REC-TYPE        PIC X(2).
           05  VOYF-VOYAGE-NO             PIC X(12).
           05  VOYF-FLEET-REF             PIC X(10).
           05  VOYF-VESSEL-NAME           PIC X(40).
           05  VOYF-PRIORITY              PIC S9(9) COMP.
           05  VOYF-EFFECTIVE-DATE        PIC 9(8).
           05  VOYF-EFFECTIVE-DATE-R REDEFINES VOYF-EFFECTIVE-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-CANCELLED-FLAG        PIC X.
           05  VOYF-SETTLEMENT-DATE       PIC 9(8).
           05  VOYF-SETTLEMENT-DATE-R REDEFINES VOYF-SETTLEMENT-DATE.
               10  VOYF-YYYY  PIC 9(4).
               10  VOYF-MM    PIC 99.
               10  VOYF-DD    PIC 99.
           05  VOYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYF-COUNTRY-CODE          PIC X(2).
           05  VOYF-INSURED-NAME          PIC X(60).
           05  VOYF-BROKER-REF            PIC X(14).
           05  VOYF-LINE-COUNT            PIC S9(9) COMP.
           05  VOYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYF-CREATED-TS            PIC X(26).
           05  VOYF-FILLER          PIC X(28).
