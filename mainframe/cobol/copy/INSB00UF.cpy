      * ==================================================================
      * COPYBOOK : INSB00UF - EMEA BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB00UF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-REMARKS               PIC X(120).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-PORT-OF-DISCHARGE     PIC X(5).
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-FILLER          PIC X(31).
