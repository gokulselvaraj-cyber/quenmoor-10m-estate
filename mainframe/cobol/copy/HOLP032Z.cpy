      * ==================================================================
      * COPYBOOK : HOLP032Z - IBERIA PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP032Z.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(10).
           05  HOLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLP-EFFECTIVE-DATE        PIC 9(8).
           05  HOLP-EFFECTIVE-DATE-R REDEFINES HOLP-EFFECTIVE-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-APPROVED-FLAG         PIC X.
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-TREATY-REF            PIC X(12).
           05  HOLP-FILLER          PIC X(27).
