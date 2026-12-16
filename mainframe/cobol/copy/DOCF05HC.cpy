      * ==================================================================
      * COPYBOOK : DOCF05HC - EMEA1FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF05HC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(12).
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCF-PRIORITY              PIC S9(9) COMP.
           05  DOCF-VESSEL-NAME           PIC X(40).
           05  DOCF-SURVEYOR-REF          PIC X(12).
           05  DOCF-COUNTRY-CODE          PIC X(2).
           05  DOCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCF-BROKER-REF            PIC X(14).
           05  DOCF-FILLER          PIC X(16).
