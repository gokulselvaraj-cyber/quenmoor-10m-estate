      * ==================================================================
      * COPYBOOK : SLIS00JT - STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS00JT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(12).
           05  SLIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIS-UPDATED-TS            PIC X(26).
           05  SLIS-LIEN-FLAG             PIC X.
           05  SLIS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIS-CREATED-BY            PIC X(12).
           05  SLIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-STATUS-CODE           PIC X(3).
           05  SLIS-FILLER          PIC X(33).
