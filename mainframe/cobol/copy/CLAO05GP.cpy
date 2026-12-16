      * ==================================================================
      * COPYBOOK : CLAO05GP - EMEA1OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO05GP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-TREATY-REF            PIC X(12).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-SURVEYOR-REF          PIC X(12).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-CREATED-BY            PIC X(12).
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-FILLER          PIC X(17).
