      * ==================================================================
      * COPYBOOK : VESF03RD - GULF FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF03RD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(16).
           05  VESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESF-CREATED-BY            PIC X(12).
           05  VESF-PORT-OF-LOADING       PIC X(5).
           05  VESF-BROKER-REF            PIC X(14).
           05  VESF-VOYAGE-REF            PIC X(16).
           05  VESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESF-CONTACT-EMAIL         PIC X(80).
           05  VESF-COUNTRY-CODE          PIC X(2).
           05  VESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESF-FILLER          PIC X(17).
