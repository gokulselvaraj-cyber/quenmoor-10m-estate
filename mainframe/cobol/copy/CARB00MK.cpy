      * ==================================================================
      * COPYBOOK : CARB00MK - EMEA BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB00MK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(16).
           05  CARB-COUNTRY-CODE          PIC X(2).
           05  CARB-CONTACT-EMAIL         PIC X(80).
           05  CARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-APPROVED-FLAG         PIC X.
           05  CARB-PORT-OF-LOADING       PIC X(5).
           05  CARB-SETTLEMENT-DATE       PIC 9(8).
           05  CARB-SETTLEMENT-DATE-R REDEFINES CARB-SETTLEMENT-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARB-SURVEYOR-REF          PIC X(12).
           05  CARB-EFFECTIVE-DATE        PIC 9(8).
           05  CARB-EFFECTIVE-DATE-R REDEFINES CARB-EFFECTIVE-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-INSURED-NAME          PIC X(60).
           05  CARB-FILLER          PIC X(36).
