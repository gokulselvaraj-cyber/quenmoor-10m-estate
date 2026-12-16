      * ==================================================================
      * COPYBOOK : BORI01Y9 - AMER INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI01Y9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(12).
           05  BORI-CONTACT-EMAIL         PIC X(80).
           05  BORI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORI-STATUS-CODE           PIC X(3).
           05  BORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORI-LINE-COUNT            PIC S9(9) COMP.
           05  BORI-SETTLEMENT-DATE       PIC 9(8).
           05  BORI-SETTLEMENT-DATE-R REDEFINES BORI-SETTLEMENT-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-SURVEYOR-REF          PIC X(12).
           05  BORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORI-COUNTRY-CODE          PIC X(2).
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
