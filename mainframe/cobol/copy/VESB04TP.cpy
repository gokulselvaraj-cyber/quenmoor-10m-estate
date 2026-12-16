      * ==================================================================
      * COPYBOOK : VESB04TP - LEVANT BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB04TP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(16).
           05  VESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESB-CONTACT-EMAIL         PIC X(80).
           05  VESB-SURVEYOR-REF          PIC X(12).
           05  VESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-PORT-OF-DISCHARGE     PIC X(5).
           05  VESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-CREATED-BY            PIC X(12).
           05  VESB-REMARKS               PIC X(120).
           05  VESB-INSURED-NAME          PIC X(60).
           05  VESB-STATUS-CODE           PIC X(3).
           05  VESB-FILLER          PIC X(29).
