      * ==================================================================
      * COPYBOOK : LIMS07CQ - IBERIA1STORAGE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMS07CQ.
           05  LIMS-REC-TYPE        PIC X(2).
           05  LIMS-LIMIT-NO              PIC X(12).
           05  LIMS-STORAGE-REF           PIC X(10).
           05  LIMS-LIEN-FLAG             PIC X.
           05  LIMS-CANCELLED-FLAG        PIC X.
           05  LIMS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMS-QUANTITY              PIC S9(9) COMP.
           05  LIMS-PERIL-CODE            PIC X(4).
           05  LIMS-COUNTRY-CODE          PIC X(2).
           05  LIMS-LINE-COUNT            PIC S9(9) COMP.
           05  LIMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMS-FILLER          PIC X(18).
