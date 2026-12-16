      * ==================================================================
      * COPYBOOK : ALLR06MA - AMER1REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR06MA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(10).
           05  ALLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLR-SETTLEMENT-DATE       PIC 9(8).
           05  ALLR-SETTLEMENT-DATE-R REDEFINES ALLR-SETTLEMENT-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-STATUS-CODE           PIC X(3).
           05  ALLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLR-CONTACT-EMAIL         PIC X(80).
           05  ALLR-QUANTITY              PIC S9(9) COMP.
           05  ALLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLR-CREATED-BY            PIC X(12).
           05  ALLR-CANCELLED-FLAG        PIC X.
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-FILLER          PIC X(26).
