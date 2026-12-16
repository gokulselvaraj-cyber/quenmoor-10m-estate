      * ==================================================================
      * COPYBOOK : POLB00Z0 - EMEA BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB00Z0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(12).
           05  POLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-TREATY-REF            PIC X(12).
           05  POLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLB-INSURED-NAME          PIC X(60).
           05  POLB-SURVEYOR-REF          PIC X(12).
           05  POLB-PERIL-CODE            PIC X(4).
           05  POLB-CREATED-BY            PIC X(12).
           05  POLB-PORT-OF-DISCHARGE     PIC X(5).
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-LINE-COUNT            PIC S9(9) COMP.
           05  POLB-COUNTRY-CODE          PIC X(2).
           05  POLB-FILLER          PIC X(28).
