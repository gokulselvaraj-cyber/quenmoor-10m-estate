      * ==================================================================
      * COPYBOOK : INSB07IF - IBERIA1BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB07IF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-SETTLEMENT-DATE       PIC 9(8).
           05  INSB-SETTLEMENT-DATE-R REDEFINES INSB-SETTLEMENT-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-REMARKS               PIC X(120).
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-FILLER          PIC X(31).
