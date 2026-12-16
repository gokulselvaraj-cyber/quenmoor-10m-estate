      * ==================================================================
      * COPYBOOK : INSF07SM - GULF1FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF07SM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-EXPIRY-DATE           PIC 9(8).
           05  INSF-EXPIRY-DATE-R REDEFINES INSF-EXPIRY-DATE.
               10  INSF-YYYY  PIC 9(4).
               10  INSF-MM    PIC 99.
               10  INSF-DD    PIC 99.
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-FILLER          PIC X(38).
