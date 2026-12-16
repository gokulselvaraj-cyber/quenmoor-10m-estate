      * ==================================================================
      * COPYBOOK : SURM0614 - APAC1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0614.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(16).
           05  SURM-PERIL-CODE            PIC X(4).
           05  SURM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURM-CREATED-TS            PIC X(26).
           05  SURM-LIEN-FLAG             PIC X.
           05  SURM-CONTACT-EMAIL         PIC X(80).
           05  SURM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURM-VOYAGE-REF            PIC X(16).
           05  SURM-VESSEL-NAME           PIC X(40).
           05  SURM-FILLER          PIC X(32).
