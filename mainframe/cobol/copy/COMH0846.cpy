      * ==================================================================
      * COPYBOOK : COMH0846 - GULF1HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH0846.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMH-PORT-OF-DISCHARGE     PIC X(5).
           05  COMH-PERIL-CODE            PIC X(4).
           05  COMH-CONTACT-EMAIL         PIC X(80).
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-VESSEL-NAME           PIC X(40).
           05  COMH-INSURED-NAME          PIC X(60).
           05  COMH-FILLER          PIC X(22).
