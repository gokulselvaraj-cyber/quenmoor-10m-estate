      * ==================================================================
      * COPYBOOK : PAYF05U4 - APAC1FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF05U4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(10).
           05  PAYF-TREATY-REF            PIC X(12).
           05  PAYF-VOYAGE-REF            PIC X(16).
           05  PAYF-CONTACT-EMAIL         PIC X(80).
           05  PAYF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYF-PRIORITY              PIC S9(9) COMP.
           05  PAYF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYF-APPROVED-FLAG         PIC X.
           05  PAYF-FILLER          PIC X(20).
