      * ==================================================================
      * COPYBOOK : CONS02G0 - NORDIC STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS02G0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-CONTACT-EMAIL         PIC X(80).
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-SETTLEMENT-DATE       PIC 9(8).
           05  CONS-SETTLEMENT-DATE-R REDEFINES CONS-SETTLEMENT-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-CREATED-BY            PIC X(12).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(16).
