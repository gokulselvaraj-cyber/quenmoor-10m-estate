      * ==================================================================
      * COPYBOOK : DOCI019O - APAC INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI019O.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(16).
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-CARGO-CLASS           PIC X(4).
           05  DOCI-PRIORITY              PIC S9(9) COMP.
           05  DOCI-PERIL-CODE            PIC X(4).
           05  DOCI-CURRENCY-CODE         PIC X(3).
           05  DOCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCI-CONTACT-EMAIL         PIC X(80).
           05  DOCI-LINE-COUNT            PIC S9(9) COMP.
           05  DOCI-APPROVED-FLAG         PIC X.
           05  DOCI-FILLER          PIC X(28).
