      * ==================================================================
      * COPYBOOK : VESC05IP - EMEA1CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC05IP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(16).
           05  VESC-INSURED-NAME          PIC X(60).
           05  VESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESC-CREATED-TS            PIC X(26).
           05  VESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-TREATY-REF            PIC X(12).
           05  VESC-EFFECTIVE-DATE        PIC 9(8).
           05  VESC-EFFECTIVE-DATE-R REDEFINES VESC-EFFECTIVE-DATE.
               10  VESC-YYYY  PIC 9(4).
               10  VESC-MM    PIC 99.
               10  VESC-DD    PIC 99.
           05  VESC-LINE-COUNT            PIC S9(9) COMP.
           05  VESC-FILLER          PIC X(17).
