      * ==================================================================
      * COPYBOOK : CURO02M3 - NORDIC OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO02M3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(16).
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-CONTACT-EMAIL         PIC X(80).
           05  CURO-VOYAGE-REF            PIC X(16).
           05  CURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURO-LIEN-FLAG             PIC X.
           05  CURO-SETTLEMENT-DATE       PIC 9(8).
           05  CURO-SETTLEMENT-DATE-R REDEFINES CURO-SETTLEMENT-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-STATUS-CODE           PIC X(3).
           05  CURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-PERIL-CODE            PIC X(4).
           05  CURO-FILLER          PIC X(19).
