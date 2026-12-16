      * ==================================================================
      * COPYBOOK : DOCI05PO - APAC1INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI05PO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(16).
           05  DOCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCI-PRIORITY              PIC S9(9) COMP.
           05  DOCI-UPDATED-TS            PIC X(26).
           05  DOCI-PERIL-CODE            PIC X(4).
           05  DOCI-CONTACT-EMAIL         PIC X(80).
           05  DOCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCI-FILLER          PIC X(28).
