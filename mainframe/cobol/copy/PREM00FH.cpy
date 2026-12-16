      * ==================================================================
      * COPYBOOK : PREM00FH - MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM00FH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(12).
           05  PREM-PORT-OF-DISCHARGE     PIC X(5).
           05  PREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREM-LIEN-FLAG             PIC X.
           05  PREM-SURVEYOR-REF          PIC X(12).
           05  PREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREM-CREATED-BY            PIC X(12).
           05  PREM-VOYAGE-REF            PIC X(16).
           05  PREM-STATUS-CODE           PIC X(3).
           05  PREM-EXPIRY-DATE           PIC 9(8).
           05  PREM-EXPIRY-DATE-R REDEFINES PREM-EXPIRY-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-REMARKS               PIC X(120).
           05  PREM-COUNTRY-CODE          PIC X(2).
           05  PREM-VESSEL-NAME           PIC X(40).
           05  PREM-FILLER          PIC X(21).
