      * ==================================================================
      * COPYBOOK : CONT00FY - TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT00FY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-CONTACT-EMAIL         PIC X(80).
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-VESSEL-NAME           PIC X(40).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONT-CURRENCY-CODE         PIC X(3).
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(38).
