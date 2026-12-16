      * ==================================================================
      * COPYBOOK : POLP06CC - AMER1PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP06CC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(10).
           05  POLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLP-CANCELLED-FLAG        PIC X.
           05  POLP-STATUS-CODE           PIC X(3).
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-SURVEYOR-REF          PIC X(12).
           05  POLP-COUNTRY-CODE          PIC X(2).
           05  POLP-PRIORITY              PIC S9(9) COMP.
           05  POLP-EXPIRY-DATE           PIC 9(8).
           05  POLP-EXPIRY-DATE-R REDEFINES POLP-EXPIRY-DATE.
               10  POLP-YYYY  PIC 9(4).
               10  POLP-MM    PIC 99.
               10  POLP-DD    PIC 99.
           05  POLP-PERIL-CODE            PIC X(4).
           05  POLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLP-FILLER          PIC X(28).
