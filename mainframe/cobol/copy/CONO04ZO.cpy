      * ==================================================================
      * COPYBOOK : CONO04ZO - LEVANT OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO04ZO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(10).
           05  CONO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONO-SURVEYOR-REF          PIC X(12).
           05  CONO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-PORT-OF-LOADING       PIC X(5).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-FILLER          PIC X(28).
