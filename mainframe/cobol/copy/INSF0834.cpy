      * ==================================================================
      * COPYBOOK : INSF0834 - GULF1FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF0834.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-BROKER-REF            PIC X(14).
           05  INSF-FILLER          PIC X(32).
