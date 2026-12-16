      * ==================================================================
      * COPYBOOK : LINC047I - BALTIC CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC047I.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(10).
           05  LINC-CREATED-BY            PIC X(12).
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-VESSEL-NAME           PIC X(40).
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-CURRENCY-CODE         PIC X(3).
           05  LINC-APPROVED-FLAG         PIC X.
           05  LINC-BROKER-REF            PIC X(14).
           05  LINC-COUNTRY-CODE          PIC X(2).
           05  LINC-INSURED-NAME          PIC X(60).
           05  LINC-VOYAGE-REF            PIC X(16).
           05  LINC-FILLER          PIC X(22).
