      * ==================================================================
      * COPYBOOK : CONI01UC - AMER INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI01UC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-PERIL-CODE            PIC X(4).
           05  CONI-PRIORITY              PIC S9(9) COMP.
           05  CONI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-CONTACT-EMAIL         PIC X(80).
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-APPROVED-FLAG         PIC X.
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-STATUS-CODE           PIC X(3).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-SURVEYOR-REF          PIC X(12).
           05  CONI-FILLER          PIC X(28).
