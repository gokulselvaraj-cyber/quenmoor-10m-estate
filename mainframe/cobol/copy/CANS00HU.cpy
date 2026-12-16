      * ==================================================================
      * COPYBOOK : CANS00HU - STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS00HU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(10).
           05  CANS-PRIORITY              PIC S9(9) COMP.
           05  CANS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANS-VESSEL-NAME           PIC X(40).
           05  CANS-CURRENCY-CODE         PIC X(3).
           05  CANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANS-QUANTITY              PIC S9(9) COMP.
           05  CANS-PERIL-CODE            PIC X(4).
           05  CANS-CONTACT-EMAIL         PIC X(80).
           05  CANS-CREATED-BY            PIC X(12).
           05  CANS-FILLER          PIC X(34).
