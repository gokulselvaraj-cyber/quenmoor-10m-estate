      * ==================================================================
      * COPYBOOK : VEST02ID - NORDIC TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST02ID.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(16).
           05  VEST-STATUS-CODE           PIC X(3).
           05  VEST-CREATED-BY            PIC X(12).
           05  VEST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VEST-PERIL-CODE            PIC X(4).
           05  VEST-APPROVED-FLAG         PIC X.
           05  VEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VEST-FILLER          PIC X(29).
