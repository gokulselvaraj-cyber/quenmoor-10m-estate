      * ==================================================================
      * COPYBOOK : SALI06EL - AMER1INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI06EL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(10).
           05  SALI-COUNTRY-CODE          PIC X(2).
           05  SALI-PRIORITY              PIC S9(9) COMP.
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALI-PERIL-CODE            PIC X(4).
           05  SALI-SURVEYOR-REF          PIC X(12).
           05  SALI-CANCELLED-FLAG        PIC X.
           05  SALI-CREATED-BY            PIC X(12).
           05  SALI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALI-LINE-COUNT            PIC S9(9) COMP.
           05  SALI-FILLER          PIC X(37).
