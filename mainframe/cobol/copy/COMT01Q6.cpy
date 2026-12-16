      * ==================================================================
      * COPYBOOK : COMT01Q6 - AMER TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT01Q6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(12).
           05  COMT-CONTACT-EMAIL         PIC X(80).
           05  COMT-EXPIRY-DATE           PIC 9(8).
           05  COMT-EXPIRY-DATE-R REDEFINES COMT-EXPIRY-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-EFFECTIVE-DATE        PIC 9(8).
           05  COMT-EFFECTIVE-DATE-R REDEFINES COMT-EFFECTIVE-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-SETTLEMENT-DATE       PIC 9(8).
           05  COMT-SETTLEMENT-DATE-R REDEFINES COMT-SETTLEMENT-DATE.
               10  COMT-YYYY  PIC 9(4).
               10  COMT-MM    PIC 99.
               10  COMT-DD    PIC 99.
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-VESSEL-NAME           PIC X(40).
           05  COMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMT-PERIL-CODE            PIC X(4).
           05  COMT-REMARKS               PIC X(120).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-FILLER          PIC X(22).
