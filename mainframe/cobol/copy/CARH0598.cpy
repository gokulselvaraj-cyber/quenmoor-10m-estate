      * ==================================================================
      * COPYBOOK : CARH0598 - EMEA1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH0598.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-SURVEYOR-REF          PIC X(12).
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARH-PORT-OF-LOADING       PIC X(5).
           05  CARH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARH-CREATED-BY            PIC X(12).
           05  CARH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARH-VESSEL-NAME           PIC X(40).
           05  CARH-FILLER          PIC X(36).
