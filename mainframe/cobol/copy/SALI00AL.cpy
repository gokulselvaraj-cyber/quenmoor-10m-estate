      * ==================================================================
      * COPYBOOK : SALI00AL - INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI00AL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-STATUS-CODE           PIC X(3).
           05  SALI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALI-INSURED-NAME          PIC X(60).
           05  SALI-APPROVED-FLAG         PIC X.
           05  SALI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-LINE-COUNT            PIC S9(9) COMP.
           05  SALI-SETTLEMENT-DATE       PIC 9(8).
           05  SALI-SETTLEMENT-DATE-R REDEFINES SALI-SETTLEMENT-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-CANCELLED-FLAG        PIC X.
           05  SALI-CARGO-CLASS           PIC X(4).
           05  SALI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALI-FILLER          PIC X(37).
