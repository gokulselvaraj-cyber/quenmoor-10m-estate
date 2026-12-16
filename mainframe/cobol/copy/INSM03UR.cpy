      * ==================================================================
      * COPYBOOK : INSM03UR - GULF MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM03UR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-FILLER          PIC X(19).
