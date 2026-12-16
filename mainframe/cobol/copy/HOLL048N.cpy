      * ==================================================================
      * COPYBOOK : HOLL048N - BALTIC LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL048N.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(12).
           05  HOLL-VOYAGE-REF            PIC X(16).
           05  HOLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-CANCELLED-FLAG        PIC X.
           05  HOLL-SURVEYOR-REF          PIC X(12).
           05  HOLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-EXPIRY-DATE           PIC 9(8).
           05  HOLL-EXPIRY-DATE-R REDEFINES HOLL-EXPIRY-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-BROKER-REF            PIC X(14).
           05  HOLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLL-CREATED-BY            PIC X(12).
           05  HOLL-CONTACT-EMAIL         PIC X(80).
           05  HOLL-FILLER          PIC X(39).
