      * ==================================================================
      * COPYBOOK : MANI056Z - EMEA1INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI056Z.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(10).
           05  MANI-EFFECTIVE-DATE        PIC 9(8).
           05  MANI-EFFECTIVE-DATE-R REDEFINES MANI-EFFECTIVE-DATE.
               10  MANI-YYYY  PIC 9(4).
               10  MANI-MM    PIC 99.
               10  MANI-DD    PIC 99.
           05  MANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANI-REMARKS               PIC X(120).
           05  MANI-INSURED-NAME          PIC X(60).
           05  MANI-SURVEYOR-REF          PIC X(12).
           05  MANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANI-CARGO-CLASS           PIC X(4).
           05  MANI-LINE-COUNT            PIC S9(9) COMP.
           05  MANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANI-CANCELLED-FLAG        PIC X.
           05  MANI-FILLER          PIC X(27).
