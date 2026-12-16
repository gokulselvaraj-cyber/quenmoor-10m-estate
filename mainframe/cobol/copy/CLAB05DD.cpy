      * ==================================================================
      * COPYBOOK : CLAB05DD - EMEA1BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB05DD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-SETTLEMENT-DATE       PIC 9(8).
           05  CLAB-SETTLEMENT-DATE-R REDEFINES CLAB-SETTLEMENT-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-CARGO-CLASS           PIC X(4).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-FILLER          PIC X(17).
