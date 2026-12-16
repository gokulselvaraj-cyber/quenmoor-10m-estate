      * ==================================================================
      * COPYBOOK : RATM039G - IBERIA MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM039G.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(12).
           05  RATM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATM-BROKER-REF            PIC X(14).
           05  RATM-CREATED-BY            PIC X(12).
           05  RATM-LIEN-FLAG             PIC X.
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-REMARKS               PIC X(120).
           05  RATM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-PORT-OF-DISCHARGE     PIC X(5).
           05  RATM-LINE-COUNT            PIC S9(9) COMP.
           05  RATM-EFFECTIVE-DATE        PIC 9(8).
           05  RATM-EFFECTIVE-DATE-R REDEFINES RATM-EFFECTIVE-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-FILLER          PIC X(20).
