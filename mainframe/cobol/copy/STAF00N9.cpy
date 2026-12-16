      * ==================================================================
      * COPYBOOK : STAF00N9 - EMEA FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF00N9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(12).
           05  STAF-CREATED-BY            PIC X(12).
           05  STAF-VESSEL-NAME           PIC X(40).
           05  STAF-QUANTITY              PIC S9(9) COMP.
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-STATUS-CODE           PIC X(3).
           05  STAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-BROKER-REF            PIC X(14).
           05  STAF-REMARKS               PIC X(120).
           05  STAF-FILLER          PIC X(37).
