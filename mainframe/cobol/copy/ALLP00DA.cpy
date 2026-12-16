      * ==================================================================
      * COPYBOOK : ALLP00DA - PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP00DA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(10).
           05  ALLP-UPDATED-TS            PIC X(26).
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLP-BROKER-REF            PIC X(14).
           05  ALLP-EXPIRY-DATE           PIC 9(8).
           05  ALLP-EXPIRY-DATE-R REDEFINES ALLP-EXPIRY-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-INSURED-NAME          PIC X(60).
           05  ALLP-CONTACT-EMAIL         PIC X(80).
           05  ALLP-LINE-COUNT            PIC S9(9) COMP.
           05  ALLP-CANCELLED-FLAG        PIC X.
           05  ALLP-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLP-FILLER          PIC X(38).
