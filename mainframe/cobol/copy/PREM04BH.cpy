      * ==================================================================
      * COPYBOOK : PREM04BH - BALTIC MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM04BH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-LINE-COUNT            PIC S9(9) COMP.
           05  PREM-PERIL-CODE            PIC X(4).
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-CREATED-BY            PIC X(12).
           05  PREM-TREATY-REF            PIC X(12).
           05  PREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREM-CONTACT-EMAIL         PIC X(80).
           05  PREM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREM-PORT-OF-DISCHARGE     PIC X(5).
           05  PREM-CANCELLED-FLAG        PIC X.
           05  PREM-CURRENCY-CODE         PIC X(3).
           05  PREM-FILLER          PIC X(21).
