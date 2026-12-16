      * ==================================================================
      * COPYBOOK : CLAC07IU - IBERIA1CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC07IU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-CANCELLED-FLAG        PIC X.
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-PRIORITY              PIC S9(9) COMP.
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-TREATY-REF            PIC X(12).
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-LIEN-FLAG             PIC X.
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-FILLER          PIC X(22).
