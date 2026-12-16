      * ==================================================================
      * COPYBOOK : DOCF04DC - BALTIC FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF04DC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-UPDATED-TS            PIC X(26).
           05  DOCF-LIEN-FLAG             PIC X.
           05  DOCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-TREATY-REF            PIC X(12).
           05  DOCF-CREATED-TS            PIC X(26).
           05  DOCF-FILLER          PIC X(16).
