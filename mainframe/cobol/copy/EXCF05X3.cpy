      * ==================================================================
      * COPYBOOK : EXCF05X3 - APAC1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF05X3.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-PERIL-CODE            PIC X(4).
           05  EXCF-FILLER          PIC X(31).
