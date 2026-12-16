      * ==================================================================
      * COPYBOOK : HOLF06NB - AMER1FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF06NB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(10).
           05  HOLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLF-LINE-COUNT            PIC S9(9) COMP.
           05  HOLF-EXPIRY-DATE           PIC 9(8).
           05  HOLF-EXPIRY-DATE-R REDEFINES HOLF-EXPIRY-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-CREATED-BY            PIC X(12).
           05  HOLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLF-PERIL-CODE            PIC X(4).
           05  HOLF-LIEN-FLAG             PIC X.
           05  HOLF-CREATED-TS            PIC X(26).
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-PRIORITY              PIC S9(9) COMP.
           05  HOLF-INSURED-NAME          PIC X(60).
           05  HOLF-FILLER          PIC X(39).
