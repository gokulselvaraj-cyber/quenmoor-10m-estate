      * ==================================================================
      * COPYBOOK : LINB00QI - EMEA BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB00QI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(12).
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-STATUS-CODE           PIC X(3).
           05  LINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINB-EXPIRY-DATE           PIC 9(8).
           05  LINB-EXPIRY-DATE-R REDEFINES LINB-EXPIRY-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-CREATED-TS            PIC X(26).
           05  LINB-LIEN-FLAG             PIC X.
           05  LINB-FILLER          PIC X(34).
