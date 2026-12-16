      * ==================================================================
      * COPYBOOK : INSO03EA - GULF OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO03EA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-LINE-COUNT            PIC S9(9) COMP.
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-FILLER          PIC X(26).
