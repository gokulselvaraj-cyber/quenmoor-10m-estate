      * ==================================================================
      * COPYBOOK : MANT085N - GULF1TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT085N.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(16).
           05  MANT-CANCELLED-FLAG        PIC X.
           05  MANT-QUANTITY              PIC S9(9) COMP.
           05  MANT-LIEN-FLAG             PIC X.
           05  MANT-CREATED-BY            PIC X(12).
           05  MANT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANT-VESSEL-NAME           PIC X(40).
           05  MANT-SETTLEMENT-DATE       PIC 9(8).
           05  MANT-SETTLEMENT-DATE-R REDEFINES MANT-SETTLEMENT-DATE.
               10  MANT-YYYY  PIC 9(4).
               10  MANT-MM    PIC 99.
               10  MANT-DD    PIC 99.
           05  MANT-FILLER          PIC X(27).
