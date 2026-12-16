      * ==================================================================
      * COPYBOOK : CLAB02DU - NORDIC BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB02DU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-FILLER          PIC X(34).
