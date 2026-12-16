      * ==================================================================
      * COPYBOOK : CONS0300 - IBERIA STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS0300.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-CREATED-TS            PIC X(26).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-SETTLEMENT-DATE       PIC 9(8).
           05  CONS-SETTLEMENT-DATE-R REDEFINES CONS-SETTLEMENT-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-REMARKS               PIC X(120).
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-COUNTRY-CODE          PIC X(2).
           05  CONS-CREATED-BY            PIC X(12).
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-FILLER          PIC X(16).
