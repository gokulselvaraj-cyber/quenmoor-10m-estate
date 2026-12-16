      * ==================================================================
      * COPYBOOK : SURB008S - BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB008S.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(12).
           05  SURB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURB-COUNTRY-CODE          PIC X(2).
           05  SURB-CANCELLED-FLAG        PIC X.
           05  SURB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURB-REMARKS               PIC X(120).
           05  SURB-SURVEYOR-REF          PIC X(12).
           05  SURB-CREATED-BY            PIC X(12).
           05  SURB-PERIL-CODE            PIC X(4).
           05  SURB-FILLER          PIC X(20).
