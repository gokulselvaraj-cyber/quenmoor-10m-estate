      * ==================================================================
      * COPYBOOK : DOCF039C - IBERIA FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF039C.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(12).
           05  DOCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCF-CREATED-TS            PIC X(26).
           05  DOCF-QUANTITY              PIC S9(9) COMP.
           05  DOCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCF-PRIORITY              PIC S9(9) COMP.
           05  DOCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCF-EXPIRY-DATE           PIC 9(8).
           05  DOCF-EXPIRY-DATE-R REDEFINES DOCF-EXPIRY-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCF-FILLER          PIC X(16).
