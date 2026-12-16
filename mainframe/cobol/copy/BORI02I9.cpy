      * ==================================================================
      * COPYBOOK : BORI02I9 - NORDIC INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI02I9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(12).
           05  BORI-PERIL-CODE            PIC X(4).
           05  BORI-PRIORITY              PIC S9(9) COMP.
           05  BORI-UPDATED-TS            PIC X(26).
           05  BORI-CREATED-BY            PIC X(12).
           05  BORI-SURVEYOR-REF          PIC X(12).
           05  BORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORI-CURRENCY-CODE         PIC X(3).
           05  BORI-REMARKS               PIC X(120).
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-CARGO-CLASS           PIC X(4).
           05  BORI-FILLER          PIC X(25).
