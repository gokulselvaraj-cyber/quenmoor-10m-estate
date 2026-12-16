      * ==================================================================
      * COPYBOOK : RETL0268 - AMER LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL0268.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(12).
           05  RETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETL-INSURED-NAME          PIC X(60).
           05  RETL-COUNTRY-CODE          PIC X(2).
           05  RETL-BROKER-REF            PIC X(14).
           05  RETL-SETTLEMENT-DATE       PIC 9(8).
           05  RETL-SETTLEMENT-DATE-R REDEFINES RETL-SETTLEMENT-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-CONTACT-EMAIL         PIC X(80).
           05  RETL-CREATED-BY            PIC X(12).
           05  RETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETL-FILLER          PIC X(24).
