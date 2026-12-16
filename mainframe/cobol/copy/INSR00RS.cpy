      * ==================================================================
      * COPYBOOK : INSR00RS - EMEA REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR00RS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(32).
