      * ==================================================================
      * COPYBOOK : AUDP0748 - NORDIC1PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP0748.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(10).
           05  AUDP-CARGO-CLASS           PIC X(4).
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-REMARKS               PIC X(120).
           05  AUDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-CREATED-BY            PIC X(12).
           05  AUDP-SURVEYOR-REF          PIC X(12).
           05  AUDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDP-EXPIRY-DATE           PIC 9(8).
           05  AUDP-EXPIRY-DATE-R REDEFINES AUDP-EXPIRY-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDP-FILLER          PIC X(24).
