      * ==================================================================
      * COPYBOOK : ALLF03XM - BALTIC FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF03XM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(12).
           05  ALLF-LINE-COUNT            PIC S9(9) COMP.
           05  ALLF-COUNTRY-CODE          PIC X(2).
           05  ALLF-CANCELLED-FLAG        PIC X.
           05  ALLF-INSURED-NAME          PIC X(60).
           05  ALLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLF-CREATED-BY            PIC X(12).
           05  ALLF-BROKER-REF            PIC X(14).
           05  ALLF-LIEN-FLAG             PIC X.
           05  ALLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLF-CURRENCY-CODE         PIC X(3).
           05  ALLF-SETTLEMENT-DATE       PIC 9(8).
           05  ALLF-SETTLEMENT-DATE-R REDEFINES ALLF-SETTLEMENT-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-REMARKS               PIC X(120).
           05  ALLF-FILLER          PIC X(26).
