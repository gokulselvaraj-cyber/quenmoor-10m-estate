      * ==================================================================
      * COPYBOOK : INSC053Y - EMEA1CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC053Y.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-EFFECTIVE-DATE        PIC 9(8).
           05  INSC-EFFECTIVE-DATE-R REDEFINES INSC-EFFECTIVE-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-FILLER          PIC X(38).
