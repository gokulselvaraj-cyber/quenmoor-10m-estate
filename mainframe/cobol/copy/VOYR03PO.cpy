      * ==================================================================
      * COPYBOOK : VOYR03PO - GULF REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR03PO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(16).
           05  VOYR-LIEN-FLAG             PIC X.
           05  VOYR-INSURED-NAME          PIC X(60).
           05  VOYR-CANCELLED-FLAG        PIC X.
           05  VOYR-CREATED-BY            PIC X(12).
           05  VOYR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYR-UPDATED-TS            PIC X(26).
           05  VOYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYR-QUANTITY              PIC S9(9) COMP.
           05  VOYR-VESSEL-NAME           PIC X(40).
           05  VOYR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYR-FILLER          PIC X(28).
