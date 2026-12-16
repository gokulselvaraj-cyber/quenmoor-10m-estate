      * ==================================================================
      * COPYBOOK : PREM04VH - LEVANT MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM04VH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-TREATY-REF            PIC X(12).
           05  PREM-QUANTITY              PIC S9(9) COMP.
           05  PREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREM-CONTACT-EMAIL         PIC X(80).
           05  PREM-BROKER-REF            PIC X(14).
           05  PREM-APPROVED-FLAG         PIC X.
           05  PREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREM-FILLER          PIC X(21).
