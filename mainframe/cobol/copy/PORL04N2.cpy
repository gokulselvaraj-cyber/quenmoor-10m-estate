      * ==================================================================
      * COPYBOOK : PORL04N2 - LEVANT LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL04N2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(16).
           05  PORL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-REMARKS               PIC X(120).
           05  PORL-CREATED-BY            PIC X(12).
           05  PORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORL-INSURED-NAME          PIC X(60).
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-LIEN-FLAG             PIC X.
           05  PORL-PORT-OF-DISCHARGE     PIC X(5).
           05  PORL-VESSEL-NAME           PIC X(40).
           05  PORL-FILLER          PIC X(30).
