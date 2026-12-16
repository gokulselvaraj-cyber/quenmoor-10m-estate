      * ==================================================================
      * COPYBOOK : LINP04FU - BALTIC PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP04FU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(12).
           05  LINP-LIEN-FLAG             PIC X.
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-SETTLEMENT-DATE       PIC 9(8).
           05  LINP-SETTLEMENT-DATE-R REDEFINES LINP-SETTLEMENT-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-TREATY-REF            PIC X(12).
           05  LINP-EFFECTIVE-DATE        PIC 9(8).
           05  LINP-EFFECTIVE-DATE-R REDEFINES LINP-EFFECTIVE-DATE.
               10  LINP-YYYY  PIC 9(4).
               10  LINP-MM    PIC 99.
               10  LINP-DD    PIC 99.
           05  LINP-CARGO-CLASS           PIC X(4).
           05  LINP-UPDATED-TS            PIC X(26).
           05  LINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINP-SURVEYOR-REF          PIC X(12).
           05  LINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINP-FILLER          PIC X(34).
