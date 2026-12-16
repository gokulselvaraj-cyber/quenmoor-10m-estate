      * ==================================================================
      * COPYBOOK : ENDT04JH - LEVANT TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT04JH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-CREATED-TS            PIC X(26).
           05  ENDT-LINE-COUNT            PIC S9(9) COMP.
           05  ENDT-PERIL-CODE            PIC X(4).
           05  ENDT-LIEN-FLAG             PIC X.
           05  ENDT-CURRENCY-CODE         PIC X(3).
           05  ENDT-SETTLEMENT-DATE       PIC 9(8).
           05  ENDT-SETTLEMENT-DATE-R REDEFINES ENDT-SETTLEMENT-DATE.
               10  ENDT-YYYY  PIC 9(4).
               10  ENDT-MM    PIC 99.
               10  ENDT-DD    PIC 99.
           05  ENDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDT-SURVEYOR-REF          PIC X(12).
           05  ENDT-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDT-APPROVED-FLAG         PIC X.
           05  ENDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDT-FILLER          PIC X(21).
