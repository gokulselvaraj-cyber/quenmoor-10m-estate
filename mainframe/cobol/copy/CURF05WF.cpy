      * ==================================================================
      * COPYBOOK : CURF05WF - APAC1FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF05WF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(16).
           05  CURF-STATUS-CODE           PIC X(3).
           05  CURF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURF-INSURED-NAME          PIC X(60).
           05  CURF-EFFECTIVE-DATE        PIC 9(8).
           05  CURF-EFFECTIVE-DATE-R REDEFINES CURF-EFFECTIVE-DATE.
               10  CURF-YYYY  PIC 9(4).
               10  CURF-MM    PIC 99.
               10  CURF-DD    PIC 99.
           05  CURF-CREATED-BY            PIC X(12).
           05  CURF-CONTACT-EMAIL         PIC X(80).
           05  CURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-COUNTRY-CODE          PIC X(2).
           05  CURF-EXPIRY-DATE           PIC 9(8).
           05  CURF-EXPIRY-DATE-R REDEFINES CURF-EXPIRY-DATE.
               10  CURF-YYYY  PIC 9(4).
               10  CURF-MM    PIC 99.
               10  CURF-DD    PIC 99.
           05  CURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-FILLER          PIC X(31).
