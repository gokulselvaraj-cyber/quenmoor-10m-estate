      * ==================================================================
      * COPYBOOK : SLIC0855 - GULF1CARGO SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIC0855.
           05  SLIC-REC-TYPE        PIC X(2).
           05  SLIC-SLIP-NO               PIC X(12).
           05  SLIC-CARGO-REF             PIC X(10).
           05  SLIC-STATUS-CODE           PIC X(3).
           05  SLIC-VESSEL-NAME           PIC X(40).
           05  SLIC-UPDATED-TS            PIC X(26).
           05  SLIC-EFFECTIVE-DATE        PIC 9(8).
           05  SLIC-EFFECTIVE-DATE-R REDEFINES SLIC-EFFECTIVE-DATE.
               10  SLIC-YYYY  PIC 9(4).
               10  SLIC-MM    PIC 99.
               10  SLIC-DD    PIC 99.
           05  SLIC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIC-REMARKS               PIC X(120).
           05  SLIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIC-TREATY-REF            PIC X(12).
           05  SLIC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIC-COUNTRY-CODE          PIC X(2).
           05  SLIC-PERIL-CODE            PIC X(4).
           05  SLIC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIC-FILLER          PIC X(33).
