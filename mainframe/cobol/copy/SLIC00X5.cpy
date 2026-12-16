      * ==================================================================
      * COPYBOOK : SLIC00X5 - EMEA CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC00X5.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(12).
           05  SLIC-QUANTITY              PIC S9(9) COMP.
           05  SLIC-CARGO-CLASS           PIC X(4).
           05  SLIC-PRIORITY              PIC S9(9) COMP.
           05  SLIC-PORT-OF-LOADING       PIC X(5).
           05  SLIC-VESSEL-NAME           PIC X(40).
           05  SLIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIC-EFFECTIVE-DATE        PIC 9(8).
           05  SLIC-EFFECTIVE-DATE-R REDEFINES SLIC-EFFECTIVE-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIC-FILLER          PIC X(33).
