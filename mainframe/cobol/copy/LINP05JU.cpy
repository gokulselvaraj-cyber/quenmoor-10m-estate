      * ==================================================================
      * COPYBOOK : LINP05JU - EMEA1PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP05JU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(10).
           05  LINP-CANCELLED-FLAG        PIC X.
           05  LINP-CARGO-CLASS           PIC X(4).
           05  LINP-APPROVED-FLAG         PIC X.
           05  LINP-STATUS-CODE           PIC X(3).
           05  LINP-BROKER-REF            PIC X(14).
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINP-PRIORITY              PIC S9(9) COMP.
           05  LINP-LIEN-FLAG             PIC X.
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-FILLER          PIC X(34).
