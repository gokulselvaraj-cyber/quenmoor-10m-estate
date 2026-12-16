      * ==================================================================
      * COPYBOOK : CONS04O0 - LEVANT STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS04O0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(12).
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-TREATY-REF            PIC X(12).
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-EFFECTIVE-DATE        PIC 9(8).
           05  CONS-EFFECTIVE-DATE-R REDEFINES CONS-EFFECTIVE-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-FILLER          PIC X(16).
