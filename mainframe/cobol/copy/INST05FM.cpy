      * ==================================================================
      * COPYBOOK : INST05FM - EMEA1TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST05FM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-PORT-OF-LOADING       PIC X(5).
           05  INST-LINE-COUNT            PIC S9(9) COMP.
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-QUANTITY              PIC S9(9) COMP.
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(26).
