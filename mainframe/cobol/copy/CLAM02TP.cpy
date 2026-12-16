      * ==================================================================
      * COPYBOOK : CLAM02TP - IBERIA MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM02TP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-VESSEL-NAME           PIC X(40).
           05  CLAM-FILLER          PIC X(29).
