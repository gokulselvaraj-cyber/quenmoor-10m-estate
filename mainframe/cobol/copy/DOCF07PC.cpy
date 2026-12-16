      * ==================================================================
      * COPYBOOK : DOCF07PC - IBERIA1FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF07PC.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(16).
           05  DOCF-CREATED-BY            PIC X(12).
           05  DOCF-APPROVED-FLAG         PIC X.
           05  DOCF-VOYAGE-REF            PIC X(16).
           05  DOCF-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCF-LINE-COUNT            PIC S9(9) COMP.
           05  DOCF-PERIL-CODE            PIC X(4).
           05  DOCF-COUNTRY-CODE          PIC X(2).
           05  DOCF-CANCELLED-FLAG        PIC X.
           05  DOCF-LIEN-FLAG             PIC X.
           05  DOCF-CURRENCY-CODE         PIC X(3).
           05  DOCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCF-FILLER          PIC X(16).
