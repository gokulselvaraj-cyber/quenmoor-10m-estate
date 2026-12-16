      * ==================================================================
      * COPYBOOK : ADJF072E - NORDIC1FLEET ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJF072E.
           05  ADJF-REC-TYPE        PIC X(2).
           05  ADJF-ADJUSTER-NO           PIC X(12).
           05  ADJF-FLEET-REF             PIC X(16).
           05  ADJF-LINE-COUNT            PIC S9(9) COMP.
           05  ADJF-SURVEYOR-REF          PIC X(12).
           05  ADJF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJF-EXPIRY-DATE           PIC 9(8).
           05  ADJF-EXPIRY-DATE-R REDEFINES ADJF-EXPIRY-DATE.
               10  ADJF-YYYY  PIC 9(4).
               10  ADJF-MM    PIC 99.
               10  ADJF-DD    PIC 99.
           05  ADJF-UPDATED-TS            PIC X(26).
           05  ADJF-CARGO-CLASS           PIC X(4).
           05  ADJF-VESSEL-NAME           PIC X(40).
           05  ADJF-PRIORITY              PIC S9(9) COMP.
           05  ADJF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJF-PERIL-CODE            PIC X(4).
           05  ADJF-VOYAGE-REF            PIC X(16).
           05  ADJF-FILLER          PIC X(30).
