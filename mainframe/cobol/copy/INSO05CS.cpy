      * ==================================================================
      * COPYBOOK : INSO05CS - EMEA1OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO05CS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-FILLER          PIC X(20).
