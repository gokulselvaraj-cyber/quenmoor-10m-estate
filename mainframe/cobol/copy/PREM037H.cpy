      * ==================================================================
      * COPYBOOK : PREM037H - IBERIA MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM037H.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-APPROVED-FLAG         PIC X.
           05  PREM-TREATY-REF            PIC X(12).
           05  PREM-STATUS-CODE           PIC X(3).
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREM-FILLER          PIC X(21).
