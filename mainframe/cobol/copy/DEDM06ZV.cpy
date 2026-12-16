      * ==================================================================
      * COPYBOOK : DEDM06ZV - NORDIC1MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM06ZV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(12).
           05  DEDM-CARGO-CLASS           PIC X(4).
           05  DEDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-PORT-OF-LOADING       PIC X(5).
           05  DEDM-LIEN-FLAG             PIC X.
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-SURVEYOR-REF          PIC X(12).
           05  DEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDM-BROKER-REF            PIC X(14).
           05  DEDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDM-FILLER          PIC X(35).
