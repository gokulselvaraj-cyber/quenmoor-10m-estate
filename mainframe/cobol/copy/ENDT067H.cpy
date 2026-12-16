      * ==================================================================
      * COPYBOOK : ENDT067H - AMER1TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT067H.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(16).
           05  ENDT-PERIL-CODE            PIC X(4).
           05  ENDT-REMARKS               PIC X(120).
           05  ENDT-CREATED-BY            PIC X(12).
           05  ENDT-SETTLEMENT-DATE       PIC 9(8).
           05  ENDT-SETTLEMENT-DATE-R REDEFINES ENDT-SETTLEMENT-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-PRIORITY              PIC S9(9) COMP.
           05  ENDT-TREATY-REF            PIC X(12).
           05  ENDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDT-VESSEL-NAME           PIC X(40).
           05  ENDT-INSURED-NAME          PIC X(60).
           05  ENDT-SURVEYOR-REF          PIC X(12).
           05  ENDT-CANCELLED-FLAG        PIC X.
           05  ENDT-FILLER          PIC X(21).
