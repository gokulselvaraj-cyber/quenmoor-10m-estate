      * ==================================================================
      * COPYBOOK : CESM02L7 - NORDIC MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM02L7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(10).
           05  CESM-PERIL-CODE            PIC X(4).
           05  CESM-VESSEL-NAME           PIC X(40).
           05  CESM-LINE-COUNT            PIC S9(9) COMP.
           05  CESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESM-LIEN-FLAG             PIC X.
           05  CESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESM-UPDATED-TS            PIC X(26).
           05  CESM-FILLER          PIC X(35).
