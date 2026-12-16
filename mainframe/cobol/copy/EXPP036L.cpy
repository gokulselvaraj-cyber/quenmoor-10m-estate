      * ==================================================================
      * COPYBOOK : EXPP036L - IBERIA PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP036L.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(12).
           05  EXPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPP-CREATED-TS            PIC X(26).
           05  EXPP-COUNTRY-CODE          PIC X(2).
           05  EXPP-REMARKS               PIC X(120).
           05  EXPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPP-INSURED-NAME          PIC X(60).
           05  EXPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPP-TREATY-REF            PIC X(12).
           05  EXPP-CARGO-CLASS           PIC X(4).
           05  EXPP-LIEN-FLAG             PIC X.
           05  EXPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPP-FILLER          PIC X(37).
