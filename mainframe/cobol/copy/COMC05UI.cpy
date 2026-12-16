      * ==================================================================
      * COPYBOOK : COMC05UI - APAC1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC05UI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(10).
           05  COMC-PERIL-CODE            PIC X(4).
           05  COMC-TREATY-REF            PIC X(12).
           05  COMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-STATUS-CODE           PIC X(3).
           05  COMC-CREATED-BY            PIC X(12).
           05  COMC-BROKER-REF            PIC X(14).
           05  COMC-FILLER          PIC X(34).
