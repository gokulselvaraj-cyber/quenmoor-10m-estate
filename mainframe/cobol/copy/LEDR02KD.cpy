      * ==================================================================
      * COPYBOOK : LEDR02KD - NORDIC REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR02KD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(12).
           05  LEDR-APPROVED-FLAG         PIC X.
           05  LEDR-COUNTRY-CODE          PIC X(2).
           05  LEDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDR-STATUS-CODE           PIC X(3).
           05  LEDR-CREATED-BY            PIC X(12).
           05  LEDR-CONTACT-EMAIL         PIC X(80).
           05  LEDR-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDR-FILLER          PIC X(29).
