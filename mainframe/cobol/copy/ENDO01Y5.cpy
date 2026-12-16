      * ==================================================================
      * COPYBOOK : ENDO01Y5 - AMER OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO01Y5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(12).
           05  ENDO-PRIORITY              PIC S9(9) COMP.
           05  ENDO-PERIL-CODE            PIC X(4).
           05  ENDO-VESSEL-NAME           PIC X(40).
           05  ENDO-CARGO-CLASS           PIC X(4).
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDO-TREATY-REF            PIC X(12).
           05  ENDO-STATUS-CODE           PIC X(3).
           05  ENDO-QUANTITY              PIC S9(9) COMP.
           05  ENDO-CONTACT-EMAIL         PIC X(80).
           05  ENDO-FILLER          PIC X(21).
