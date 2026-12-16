      * ==================================================================
      * COPYBOOK : INSF05C3 - EMEA1FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF05C3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-SURVEYOR-REF          PIC X(12).
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-REMARKS               PIC X(120).
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(19).
