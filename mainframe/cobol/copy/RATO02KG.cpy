      * ==================================================================
      * COPYBOOK : RATO02KG - NORDIC OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO02KG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(10).
           05  RATO-TREATY-REF            PIC X(12).
           05  RATO-CREATED-BY            PIC X(12).
           05  RATO-COUNTRY-CODE          PIC X(2).
           05  RATO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATO-SURVEYOR-REF          PIC X(12).
           05  RATO-CONTACT-EMAIL         PIC X(80).
           05  RATO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATO-FILLER          PIC X(32).
