      * ==================================================================
      * COPYBOOK : SLIB04O5 - LEVANT BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB04O5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-APPROVED-FLAG         PIC X.
           05  SLIB-CREATED-BY            PIC X(12).
           05  SLIB-UPDATED-TS            PIC X(26).
           05  SLIB-PRIORITY              PIC S9(9) COMP.
           05  SLIB-SETTLEMENT-DATE       PIC 9(8).
           05  SLIB-SETTLEMENT-DATE-R REDEFINES SLIB-SETTLEMENT-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-SURVEYOR-REF          PIC X(12).
           05  SLIB-EFFECTIVE-DATE        PIC 9(8).
           05  SLIB-EFFECTIVE-DATE-R REDEFINES SLIB-EFFECTIVE-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-FILLER          PIC X(21).
