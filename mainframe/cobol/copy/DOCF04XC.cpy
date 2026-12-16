      * ==================================================================
      * COPYBOOK : DOCF04XC - LEVANT FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF04XC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-PERIL-CODE            PIC X(4).
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-CANCELLED-FLAG        PIC X.
           05  DOCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-SURVEYOR-REF          PIC X(12).
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-LIEN-FLAG             PIC X.
           05  DOCF-CREATED-TS            PIC X(26).
           05  DOCF-FILLER          PIC X(16).
