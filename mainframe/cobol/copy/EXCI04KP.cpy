      * ==================================================================
      * COPYBOOK : EXCI04KP - LEVANT INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI04KP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-LIEN-FLAG             PIC X.
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-FILLER          PIC X(17).
