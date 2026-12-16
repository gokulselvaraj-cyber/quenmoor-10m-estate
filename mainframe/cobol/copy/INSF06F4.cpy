      * ==================================================================
      * COPYBOOK : INSF06F4 - AMER1FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF06F4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSF-REMARKS               PIC X(120).
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-VESSEL-NAME           PIC X(40).
           05  INSF-FILLER          PIC X(32).
