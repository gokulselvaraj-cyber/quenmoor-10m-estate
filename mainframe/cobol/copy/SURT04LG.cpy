      * ==================================================================
      * COPYBOOK : SURT04LG - LEVANT TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT04LG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(10).
           05  SURT-CONTACT-EMAIL         PIC X(80).
           05  SURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURT-APPROVED-FLAG         PIC X.
           05  SURT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURT-VOYAGE-REF            PIC X(16).
           05  SURT-CREATED-BY            PIC X(12).
           05  SURT-PORT-OF-LOADING       PIC X(5).
           05  SURT-VESSEL-NAME           PIC X(40).
           05  SURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURT-FILLER          PIC X(20).
