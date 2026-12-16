      * ==================================================================
      * COPYBOOK : LINB02YI - IBERIA BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB02YI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(12).
           05  LINB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINB-EFFECTIVE-DATE        PIC 9(8).
           05  LINB-EFFECTIVE-DATE-R REDEFINES LINB-EFFECTIVE-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-PORT-OF-DISCHARGE     PIC X(5).
           05  LINB-CURRENCY-CODE         PIC X(3).
           05  LINB-REMARKS               PIC X(120).
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-EXPIRY-DATE           PIC 9(8).
           05  LINB-EXPIRY-DATE-R REDEFINES LINB-EXPIRY-DATE.
               10  LINB-YYYY  PIC 9(4).
               10  LINB-MM    PIC 99.
               10  LINB-DD    PIC 99.
           05  LINB-FILLER          PIC X(34).
