      * ==================================================================
      * COPYBOOK : EXCF010D - EMEA FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF010D.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-INSURED-NAME          PIC X(60).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-PERIL-CODE            PIC X(4).
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-FILLER          PIC X(29).
