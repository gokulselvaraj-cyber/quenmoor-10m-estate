      * ==================================================================
      * COPYBOOK : MANP05AB - EMEA1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP05AB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(16).
           05  MANP-LINE-COUNT            PIC S9(9) COMP.
           05  MANP-VOYAGE-REF            PIC X(16).
           05  MANP-CARGO-CLASS           PIC X(4).
           05  MANP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANP-VESSEL-NAME           PIC X(40).
           05  MANP-EFFECTIVE-DATE        PIC 9(8).
           05  MANP-EFFECTIVE-DATE-R REDEFINES MANP-EFFECTIVE-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-REMARKS               PIC X(120).
           05  MANP-STATUS-CODE           PIC X(3).
           05  MANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-FILLER          PIC X(27).
