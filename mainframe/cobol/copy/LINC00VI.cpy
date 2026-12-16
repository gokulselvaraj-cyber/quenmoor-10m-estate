      * ==================================================================
      * COPYBOOK : LINC00VI - EMEA CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC00VI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINC-COUNTRY-CODE          PIC X(2).
           05  LINC-SURVEYOR-REF          PIC X(12).
           05  LINC-STATUS-CODE           PIC X(3).
           05  LINC-TREATY-REF            PIC X(12).
           05  LINC-VESSEL-NAME           PIC X(40).
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-LINE-COUNT            PIC S9(9) COMP.
           05  LINC-FILLER          PIC X(22).
