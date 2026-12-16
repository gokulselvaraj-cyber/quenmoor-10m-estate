      * ==================================================================
      * COPYBOOK : ACCM01VY - AMER MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM01VY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-CONTACT-EMAIL         PIC X(80).
           05  ACCM-EFFECTIVE-DATE        PIC 9(8).
           05  ACCM-EFFECTIVE-DATE-R REDEFINES ACCM-EFFECTIVE-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCM-COUNTRY-CODE          PIC X(2).
           05  ACCM-VESSEL-NAME           PIC X(40).
           05  ACCM-SURVEYOR-REF          PIC X(12).
           05  ACCM-FILLER          PIC X(38).
