      * ==================================================================
      * COPYBOOK : SLIS03BT - IBERIA STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS03BT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(12).
           05  SLIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-LIEN-FLAG             PIC X.
           05  SLIS-CANCELLED-FLAG        PIC X.
           05  SLIS-STATUS-CODE           PIC X(3).
           05  SLIS-VOYAGE-REF            PIC X(16).
           05  SLIS-SETTLEMENT-DATE       PIC 9(8).
           05  SLIS-SETTLEMENT-DATE-R REDEFINES SLIS-SETTLEMENT-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-EFFECTIVE-DATE        PIC 9(8).
           05  SLIS-EFFECTIVE-DATE-R REDEFINES SLIS-EFFECTIVE-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-CREATED-BY            PIC X(12).
           05  SLIS-CARGO-CLASS           PIC X(4).
           05  SLIS-FILLER          PIC X(33).
