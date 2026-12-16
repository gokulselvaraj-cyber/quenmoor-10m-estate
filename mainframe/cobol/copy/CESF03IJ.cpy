      * ==================================================================
      * COPYBOOK : CESF03IJ - GULF FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF03IJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(16).
           05  CESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESF-SURVEYOR-REF          PIC X(12).
           05  CESF-STATUS-CODE           PIC X(3).
           05  CESF-EXPIRY-DATE           PIC 9(8).
           05  CESF-EXPIRY-DATE-R REDEFINES CESF-EXPIRY-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESF-SETTLEMENT-DATE       PIC 9(8).
           05  CESF-SETTLEMENT-DATE-R REDEFINES CESF-SETTLEMENT-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-REMARKS               PIC X(120).
           05  CESF-FILLER          PIC X(35).
