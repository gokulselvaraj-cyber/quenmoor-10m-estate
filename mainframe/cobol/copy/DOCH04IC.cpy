      * ==================================================================
      * COPYBOOK : DOCH04IC - LEVANT HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH04IC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(10).
           05  DOCH-CARGO-CLASS           PIC X(4).
           05  DOCH-STATUS-CODE           PIC X(3).
           05  DOCH-APPROVED-FLAG         PIC X.
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-CURRENCY-CODE         PIC X(3).
           05  DOCH-PRIORITY              PIC S9(9) COMP.
           05  DOCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCH-CREATED-BY            PIC X(12).
           05  DOCH-CONTACT-EMAIL         PIC X(80).
           05  DOCH-INSURED-NAME          PIC X(60).
           05  DOCH-FILLER          PIC X(28).
