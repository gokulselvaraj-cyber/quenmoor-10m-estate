      * ==================================================================
      * COPYBOOK : CESP07Q7 - IBERIA1PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP07Q7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(12).
           05  CESP-CREATED-BY            PIC X(12).
           05  CESP-STATUS-CODE           PIC X(3).
           05  CESP-SURVEYOR-REF          PIC X(12).
           05  CESP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESP-VOYAGE-REF            PIC X(16).
           05  CESP-PERIL-CODE            PIC X(4).
           05  CESP-SETTLEMENT-DATE       PIC 9(8).
           05  CESP-SETTLEMENT-DATE-R REDEFINES CESP-SETTLEMENT-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESP-CONTACT-EMAIL         PIC X(80).
           05  CESP-FILLER          PIC X(23).
