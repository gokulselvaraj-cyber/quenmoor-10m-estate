      * ==================================================================
      * COPYBOOK : COMC03MI - GULF CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC03MI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(10).
           05  COMC-STATUS-CODE           PIC X(3).
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-COUNTRY-CODE          PIC X(2).
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-VOYAGE-REF            PIC X(16).
           05  COMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-CONTACT-EMAIL         PIC X(80).
           05  COMC-FILLER          PIC X(34).
