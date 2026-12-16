      * ==================================================================
      * COPYBOOK : DOCF075C - NORDIC1FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF075C.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-CREATED-BY            PIC X(12).
           05  DOCF-REMARKS               PIC X(120).
           05  DOCF-BROKER-REF            PIC X(14).
           05  DOCF-LIEN-FLAG             PIC X.
           05  DOCF-PRIORITY              PIC S9(9) COMP.
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-CANCELLED-FLAG        PIC X.
           05  DOCF-LINE-COUNT            PIC S9(9) COMP.
           05  DOCF-SURVEYOR-REF          PIC X(12).
           05  DOCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCF-VOYAGE-REF            PIC X(16).
           05  DOCF-FILLER          PIC X(16).
