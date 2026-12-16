      * ==================================================================
      * COPYBOOK : CANI0746 - NORDIC1INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI0746.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(10).
           05  CANI-PERIL-CODE            PIC X(4).
           05  CANI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-APPROVED-FLAG         PIC X.
           05  CANI-SURVEYOR-REF          PIC X(12).
           05  CANI-REMARKS               PIC X(120).
           05  CANI-FILLER          PIC X(22).
