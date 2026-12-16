      * ==================================================================
      * COPYBOOK : DEDF02D7 - NORDIC FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF02D7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(10).
           05  DEDF-CREATED-TS            PIC X(26).
           05  DEDF-EXPIRY-DATE           PIC 9(8).
           05  DEDF-EXPIRY-DATE-R REDEFINES DEDF-EXPIRY-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-CREATED-BY            PIC X(12).
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-VESSEL-NAME           PIC X(40).
           05  DEDF-UPDATED-TS            PIC X(26).
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDF-FILLER          PIC X(35).
