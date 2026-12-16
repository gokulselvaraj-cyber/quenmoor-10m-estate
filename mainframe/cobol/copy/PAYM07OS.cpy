      * ==================================================================
      * COPYBOOK : PAYM07OS - IBERIA1MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM07OS.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(16).
           05  PAYM-CREATED-BY            PIC X(12).
           05  PAYM-PERIL-CODE            PIC X(4).
           05  PAYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYM-VESSEL-NAME           PIC X(40).
           05  PAYM-VOYAGE-REF            PIC X(16).
           05  PAYM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-CANCELLED-FLAG        PIC X.
           05  PAYM-UPDATED-TS            PIC X(26).
           05  PAYM-LIEN-FLAG             PIC X.
           05  PAYM-PORT-OF-LOADING       PIC X(5).
           05  PAYM-FILLER          PIC X(20).
