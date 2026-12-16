      * ==================================================================
      * COPYBOOK : RENM0745 - NORDIC1MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM0745.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(10).
           05  RENM-BROKER-REF            PIC X(14).
           05  RENM-APPROVED-FLAG         PIC X.
           05  RENM-PERIL-CODE            PIC X(4).
           05  RENM-SURVEYOR-REF          PIC X(12).
           05  RENM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENM-VESSEL-NAME           PIC X(40).
           05  RENM-CONTACT-EMAIL         PIC X(80).
           05  RENM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENM-PORT-OF-LOADING       PIC X(5).
           05  RENM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-FILLER          PIC X(21).
