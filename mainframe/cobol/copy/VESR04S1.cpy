      * ==================================================================
      * COPYBOOK : VESR04S1 - LEVANT REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR04S1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(16).
           05  VESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESR-CARGO-CLASS           PIC X(4).
           05  VESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESR-LINE-COUNT            PIC S9(9) COMP.
           05  VESR-SETTLEMENT-DATE       PIC 9(8).
           05  VESR-SETTLEMENT-DATE-R REDEFINES VESR-SETTLEMENT-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-CREATED-BY            PIC X(12).
           05  VESR-VOYAGE-REF            PIC X(16).
           05  VESR-CANCELLED-FLAG        PIC X.
           05  VESR-FILLER          PIC X(17).
