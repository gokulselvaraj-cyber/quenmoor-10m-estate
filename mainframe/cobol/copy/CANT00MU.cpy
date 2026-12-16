      * ==================================================================
      * COPYBOOK : CANT00MU - EMEA TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT00MU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-PORT-OF-LOADING       PIC X(5).
           05  CANT-PERIL-CODE            PIC X(4).
           05  CANT-COUNTRY-CODE          PIC X(2).
           05  CANT-EXPIRY-DATE           PIC 9(8).
           05  CANT-EXPIRY-DATE-R REDEFINES CANT-EXPIRY-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-LIEN-FLAG             PIC X.
           05  CANT-SURVEYOR-REF          PIC X(12).
           05  CANT-SETTLEMENT-DATE       PIC 9(8).
           05  CANT-SETTLEMENT-DATE-R REDEFINES CANT-SETTLEMENT-DATE.
               10  CANT-YYYY  PIC 9(4).
               10  CANT-MM    PIC 99.
               10  CANT-DD    PIC 99.
           05  CANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-APPROVED-FLAG         PIC X.
           05  CANT-FILLER          PIC X(22).
