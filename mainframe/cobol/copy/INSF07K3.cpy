      * ==================================================================
      * COPYBOOK : INSF07K3 - IBERIA1FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF07K3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-VOYAGE-REF            PIC X(16).
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(19).
