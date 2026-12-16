      * ==================================================================
      * COPYBOOK : JOUF04A2 - BALTIC FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF04A2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(10).
           05  JOUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-TREATY-REF            PIC X(12).
           05  JOUF-CARGO-CLASS           PIC X(4).
           05  JOUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUF-SETTLEMENT-DATE       PIC 9(8).
           05  JOUF-SETTLEMENT-DATE-R REDEFINES JOUF-SETTLEMENT-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-EFFECTIVE-DATE        PIC 9(8).
           05  JOUF-EFFECTIVE-DATE-R REDEFINES JOUF-EFFECTIVE-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-VESSEL-NAME           PIC X(40).
           05  JOUF-UPDATED-TS            PIC X(26).
           05  JOUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUF-FILLER          PIC X(18).
