      * ==================================================================
      * COPYBOOK : RATI02R4 - NORDIC INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI02R4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(10).
           05  RATI-SURVEYOR-REF          PIC X(12).
           05  RATI-EXPIRY-DATE           PIC 9(8).
           05  RATI-EXPIRY-DATE-R REDEFINES RATI-EXPIRY-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATI-APPROVED-FLAG         PIC X.
           05  RATI-PORT-OF-DISCHARGE     PIC X(5).
           05  RATI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATI-LIEN-FLAG             PIC X.
           05  RATI-FILLER          PIC X(32).
