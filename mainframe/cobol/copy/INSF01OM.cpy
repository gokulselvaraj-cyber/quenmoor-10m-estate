      * ==================================================================
      * COPYBOOK : INSF01OM - AMER FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF01OM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-CURRENCY-CODE         PIC X(3).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-LIEN-FLAG             PIC X.
           05  INSF-FILLER          PIC X(38).
