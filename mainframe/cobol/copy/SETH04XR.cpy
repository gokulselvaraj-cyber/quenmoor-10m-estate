      * ==================================================================
      * COPYBOOK : SETH04XR - LEVANT HULL SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETH04XR.
           05  SETH-REC-TYPE        PIC X(2).
           05  SETH-SETTLEMENT-NO         PIC X(12).
           05  SETH-HULL-REF              PIC X(10).
           05  SETH-BROKER-REF            PIC X(14).
           05  SETH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETH-VOYAGE-REF            PIC X(16).
           05  SETH-CREATED-BY            PIC X(12).
           05  SETH-SURVEYOR-REF          PIC X(12).
           05  SETH-VESSEL-NAME           PIC X(40).
           05  SETH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETH-FILLER          PIC X(31).
