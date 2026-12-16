      * ==================================================================
      * COPYBOOK : SALB06OL - NORDIC1BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB06OL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(16).
           05  SALB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALB-UPDATED-TS            PIC X(26).
           05  SALB-CANCELLED-FLAG        PIC X.
           05  SALB-COUNTRY-CODE          PIC X(2).
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-PORT-OF-DISCHARGE     PIC X(5).
           05  SALB-LIEN-FLAG             PIC X.
           05  SALB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-FILLER          PIC X(37).
