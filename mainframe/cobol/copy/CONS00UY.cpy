      * ==================================================================
      * COPYBOOK : CONS00UY - EMEA STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS00UY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-VESSEL-NAME           PIC X(40).
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-EFFECTIVE-DATE        PIC 9(8).
           05  CONS-EFFECTIVE-DATE-R REDEFINES CONS-EFFECTIVE-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-REMARKS               PIC X(120).
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(26).
