      * ==================================================================
      * COPYBOOK : ADJH03VE - GULF HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH03VE.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(12).
           05  ADJH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJH-VOYAGE-REF            PIC X(16).
           05  ADJH-PORT-OF-LOADING       PIC X(5).
           05  ADJH-SURVEYOR-REF          PIC X(12).
           05  ADJH-LINE-COUNT            PIC S9(9) COMP.
           05  ADJH-PRIORITY              PIC S9(9) COMP.
           05  ADJH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJH-FILLER          PIC X(18).
