      * ==================================================================
      * COPYBOOK : CONS0580 - EMEA1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS0580.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-EXPIRY-DATE           PIC 9(8).
           05  CONS-EXPIRY-DATE-R REDEFINES CONS-EXPIRY-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-REMARKS               PIC X(120).
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-FILLER          PIC X(16).
