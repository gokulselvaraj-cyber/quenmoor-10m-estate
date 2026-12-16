      * ==================================================================
      * COPYBOOK : EXPP02ML - NORDIC PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP02ML.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(16).
           05  EXPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPP-CONTACT-EMAIL         PIC X(80).
           05  EXPP-COUNTRY-CODE          PIC X(2).
           05  EXPP-BROKER-REF            PIC X(14).
           05  EXPP-PORT-OF-LOADING       PIC X(5).
           05  EXPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPP-CREATED-BY            PIC X(12).
           05  EXPP-FILLER          PIC X(37).
