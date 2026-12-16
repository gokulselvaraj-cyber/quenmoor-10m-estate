      * ==================================================================
      * COPYBOOK : CESP01M7 - APAC PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP01M7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(12).
           05  CESP-QUANTITY              PIC S9(9) COMP.
           05  CESP-PERIL-CODE            PIC X(4).
           05  CESP-CURRENCY-CODE         PIC X(3).
           05  CESP-VESSEL-NAME           PIC X(40).
           05  CESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESP-SURVEYOR-REF          PIC X(12).
           05  CESP-COUNTRY-CODE          PIC X(2).
           05  CESP-CREATED-TS            PIC X(26).
           05  CESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-REMARKS               PIC X(120).
           05  CESP-STATUS-CODE           PIC X(3).
           05  CESP-FILLER          PIC X(23).
