      * ==================================================================
      * COPYBOOK : DOCL00UO - EMEA LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL00UO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-LIEN-FLAG             PIC X.
           05  DOCL-COUNTRY-CODE          PIC X(2).
           05  DOCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCL-REMARKS               PIC X(120).
           05  DOCL-PORT-OF-LOADING       PIC X(5).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-STATUS-CODE           PIC X(3).
           05  DOCL-FILLER          PIC X(16).
