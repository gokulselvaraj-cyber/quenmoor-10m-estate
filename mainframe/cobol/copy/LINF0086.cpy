      * ==================================================================
      * COPYBOOK : LINF0086 - FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF0086.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(12).
           05  LINF-VOYAGE-REF            PIC X(16).
           05  LINF-VESSEL-NAME           PIC X(40).
           05  LINF-UPDATED-TS            PIC X(26).
           05  LINF-CREATED-BY            PIC X(12).
           05  LINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINF-COUNTRY-CODE          PIC X(2).
           05  LINF-APPROVED-FLAG         PIC X.
           05  LINF-STATUS-CODE           PIC X(3).
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-LIEN-FLAG             PIC X.
           05  LINF-CONTACT-EMAIL         PIC X(80).
           05  LINF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINF-FILLER          PIC X(22).
