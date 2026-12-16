      * ==================================================================
      * COPYBOOK : SALM05SX - APAC1MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM05SX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(12).
           05  SALM-LIEN-FLAG             PIC X.
           05  SALM-CREATED-TS            PIC X(26).
           05  SALM-PRIORITY              PIC S9(9) COMP.
           05  SALM-EFFECTIVE-DATE        PIC 9(8).
           05  SALM-EFFECTIVE-DATE-R REDEFINES SALM-EFFECTIVE-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-CONTACT-EMAIL         PIC X(80).
           05  SALM-VOYAGE-REF            PIC X(16).
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-VESSEL-NAME           PIC X(40).
           05  SALM-CARGO-CLASS           PIC X(4).
           05  SALM-SETTLEMENT-DATE       PIC 9(8).
           05  SALM-SETTLEMENT-DATE-R REDEFINES SALM-SETTLEMENT-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-QUANTITY              PIC S9(9) COMP.
           05  SALM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALM-FILLER          PIC X(25).
