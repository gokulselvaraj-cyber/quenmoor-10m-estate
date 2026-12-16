      * ==================================================================
      * COPYBOOK : INCT02J1 - NORDIC TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT02J1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(16).
           05  INCT-PRIORITY              PIC S9(9) COMP.
           05  INCT-SETTLEMENT-DATE       PIC 9(8).
           05  INCT-SETTLEMENT-DATE-R REDEFINES INCT-SETTLEMENT-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-INSURED-NAME          PIC X(60).
           05  INCT-EFFECTIVE-DATE        PIC 9(8).
           05  INCT-EFFECTIVE-DATE-R REDEFINES INCT-EFFECTIVE-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-CREATED-BY            PIC X(12).
           05  INCT-REMARKS               PIC X(120).
           05  INCT-CANCELLED-FLAG        PIC X.
           05  INCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCT-CONTACT-EMAIL         PIC X(80).
           05  INCT-FILLER          PIC X(29).
