      * ==================================================================
      * COPYBOOK : LINB042I - BALTIC BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB042I.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(16).
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-EXPIRY-DATE           PIC 9(8).
           05  LINB-EXPIRY-DATE-R REDEFINES LINB-EXPIRY-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-VESSEL-NAME           PIC X(40).
           05  LINB-SETTLEMENT-DATE       PIC 9(8).
           05  LINB-SETTLEMENT-DATE-R REDEFINES LINB-SETTLEMENT-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-CONTACT-EMAIL         PIC X(80).
           05  LINB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-PERIL-CODE            PIC X(4).
           05  LINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINB-UPDATED-TS            PIC X(26).
           05  LINB-SURVEYOR-REF          PIC X(12).
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-FILLER          PIC X(34).
