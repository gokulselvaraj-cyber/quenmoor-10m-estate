      * ==================================================================
      * COPYBOOK : JOUT01D2 - APAC TRANSIT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUT01D2.
           05  JOUT-REC-TYPE        PIC X(2).
           05  JOUT-JOURNAL-NO            PIC X(12).
           05  JOUT-TRANSIT-REF           PIC X(12).
           05  JOUT-APPROVED-FLAG         PIC X.
           05  JOUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUT-EFFECTIVE-DATE        PIC 9(8).
           05  JOUT-EFFECTIVE-DATE-R REDEFINES JOUT-EFFECTIVE-DATE.
               10  JOUT-YYYY  PIC 9(4).
               10  JOUT-MM    PIC 99.
               10  JOUT-DD    PIC 99.
           05  JOUT-REMARKS               PIC X(120).
           05  JOUT-SURVEYOR-REF          PIC X(12).
           05  JOUT-CARGO-CLASS           PIC X(4).
           05  JOUT-PERIL-CODE            PIC X(4).
           05  JOUT-UPDATED-TS            PIC X(26).
           05  JOUT-LINE-COUNT            PIC S9(9) COMP.
           05  JOUT-PORT-OF-LOADING       PIC X(5).
           05  JOUT-FILLER          PIC X(30).
