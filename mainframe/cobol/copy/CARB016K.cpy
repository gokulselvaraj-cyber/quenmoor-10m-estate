      * ==================================================================
      * COPYBOOK : CARB016K - APAC BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB016K.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(16).
           05  CARB-CREATED-BY            PIC X(12).
           05  CARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-COUNTRY-CODE          PIC X(2).
           05  CARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARB-REMARKS               PIC X(120).
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-CANCELLED-FLAG        PIC X.
           05  CARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARB-SURVEYOR-REF          PIC X(12).
           05  CARB-EFFECTIVE-DATE        PIC 9(8).
           05  CARB-EFFECTIVE-DATE-R REDEFINES CARB-EFFECTIVE-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-STATUS-CODE           PIC X(3).
           05  CARB-FILLER          PIC X(36).
