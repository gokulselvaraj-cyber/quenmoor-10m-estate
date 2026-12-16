      * ==================================================================
      * COPYBOOK : EXCF02L3 - NORDIC FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF02L3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-FILLER          PIC X(31).
