      * ==================================================================
      * COPYBOOK : LIMS05OQ - APAC1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS05OQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(12).
           05  LIMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-PRIORITY              PIC S9(9) COMP.
           05  LIMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMS-PERIL-CODE            PIC X(4).
           05  LIMS-CARGO-CLASS           PIC X(4).
           05  LIMS-TREATY-REF            PIC X(12).
           05  LIMS-PORT-OF-LOADING       PIC X(5).
           05  LIMS-QUANTITY              PIC S9(9) COMP.
           05  LIMS-FILLER          PIC X(18).
