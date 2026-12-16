      * ==================================================================
      * COPYBOOK : INCS0421 - BALTIC STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS0421.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(12).
           05  INCS-STATUS-CODE           PIC X(3).
           05  INCS-PRIORITY              PIC S9(9) COMP.
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-CREATED-BY            PIC X(12).
           05  INCS-CREATED-TS            PIC X(26).
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-EFFECTIVE-DATE        PIC 9(8).
           05  INCS-EFFECTIVE-DATE-R REDEFINES INCS-EFFECTIVE-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCS-CARGO-CLASS           PIC X(4).
           05  INCS-UPDATED-TS            PIC X(26).
           05  INCS-CONTACT-EMAIL         PIC X(80).
           05  INCS-FILLER          PIC X(17).
