      * ==================================================================
      * COPYBOOK : REFT03X7 - BALTIC TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT03X7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(10).
           05  REFT-VESSEL-NAME           PIC X(40).
           05  REFT-VOYAGE-REF            PIC X(16).
           05  REFT-SETTLEMENT-DATE       PIC 9(8).
           05  REFT-SETTLEMENT-DATE-R REDEFINES REFT-SETTLEMENT-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-LIEN-FLAG             PIC X.
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-PERIL-CODE            PIC X(4).
           05  REFT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFT-LINE-COUNT            PIC S9(9) COMP.
           05  REFT-REMARKS               PIC X(120).
           05  REFT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFT-FILLER          PIC X(35).
