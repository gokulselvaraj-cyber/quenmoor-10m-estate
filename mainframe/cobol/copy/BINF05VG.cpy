      * ==================================================================
      * COPYBOOK : BINF05VG - APAC1FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF05VG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(12).
           05  BINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINF-INSURED-NAME          PIC X(60).
           05  BINF-SURVEYOR-REF          PIC X(12).
           05  BINF-EFFECTIVE-DATE        PIC 9(8).
           05  BINF-EFFECTIVE-DATE-R REDEFINES BINF-EFFECTIVE-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-CARGO-CLASS           PIC X(4).
           05  BINF-PORT-OF-DISCHARGE     PIC X(5).
           05  BINF-TREATY-REF            PIC X(12).
           05  BINF-CREATED-BY            PIC X(12).
           05  BINF-FILLER          PIC X(20).
