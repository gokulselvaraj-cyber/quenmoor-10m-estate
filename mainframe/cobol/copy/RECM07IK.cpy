      * ==================================================================
      * COPYBOOK : RECM07IK - IBERIA1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM07IK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-SETTLEMENT-DATE       PIC 9(8).
           05  RECM-SETTLEMENT-DATE-R REDEFINES RECM-SETTLEMENT-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-FILLER          PIC X(36).
