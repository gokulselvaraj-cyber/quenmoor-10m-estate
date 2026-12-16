      * ==================================================================
      * COPYBOOK : DEDH06Y7 - NORDIC1HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH06Y7.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDH-PRIORITY              PIC S9(9) COMP.
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDH-APPROVED-FLAG         PIC X.
           05  DEDH-REMARKS               PIC X(120).
           05  DEDH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDH-BROKER-REF            PIC X(14).
           05  DEDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDH-PORT-OF-LOADING       PIC X(5).
           05  DEDH-FILLER          PIC X(23).
