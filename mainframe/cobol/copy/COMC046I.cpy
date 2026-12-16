      * ==================================================================
      * COPYBOOK : COMC046I - BALTIC CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC046I.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(12).
           05  COMC-INSURED-NAME          PIC X(60).
           05  COMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-QUANTITY              PIC S9(9) COMP.
           05  COMC-LIEN-FLAG             PIC X.
           05  COMC-SURVEYOR-REF          PIC X(12).
           05  COMC-PRIORITY              PIC S9(9) COMP.
           05  COMC-CREATED-BY            PIC X(12).
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-COUNTRY-CODE          PIC X(2).
           05  COMC-FILLER          PIC X(34).
