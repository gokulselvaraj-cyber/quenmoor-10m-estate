      * ==================================================================
      * COPYBOOK : ALLM05SA - APAC1MARINE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLM05SA.
           05  ALLM-REC-TYPE        PIC X(2).
           05  ALLM-ALLOCATION-NO         PIC X(12).
           05  ALLM-MARINE-REF            PIC X(12).
           05  ALLM-PRIORITY              PIC S9(9) COMP.
           05  ALLM-EXPIRY-DATE           PIC 9(8).
           05  ALLM-EXPIRY-DATE-R REDEFINES ALLM-EXPIRY-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-LIEN-FLAG             PIC X.
           05  ALLM-APPROVED-FLAG         PIC X.
           05  ALLM-EFFECTIVE-DATE        PIC 9(8).
           05  ALLM-EFFECTIVE-DATE-R REDEFINES ALLM-EFFECTIVE-DATE.
               10  ALLM-YYYY  PIC 9(4).
               10  ALLM-MM    PIC 99.
               10  ALLM-DD    PIC 99.
           05  ALLM-SURVEYOR-REF          PIC X(12).
           05  ALLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLM-CANCELLED-FLAG        PIC X.
           05  ALLM-CREATED-BY            PIC X(12).
           05  ALLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLM-FILLER          PIC X(26).
