      * ==================================================================
      * COPYBOOK : JOUF0722 - NORDIC1FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF0722.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(10).
           05  JOUF-SURVEYOR-REF          PIC X(12).
           05  JOUF-QUANTITY              PIC S9(9) COMP.
           05  JOUF-CARGO-CLASS           PIC X(4).
           05  JOUF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUF-CONTACT-EMAIL         PIC X(80).
           05  JOUF-VESSEL-NAME           PIC X(40).
           05  JOUF-SETTLEMENT-DATE       PIC 9(8).
           05  JOUF-SETTLEMENT-DATE-R REDEFINES JOUF-SETTLEMENT-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-INSURED-NAME          PIC X(60).
           05  JOUF-CREATED-TS            PIC X(26).
           05  JOUF-FILLER          PIC X(18).
