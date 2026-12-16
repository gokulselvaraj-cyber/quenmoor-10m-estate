      * ==================================================================
      * COPYBOOK : INSO00CS - OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO00CS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-INSURED-NAME          PIC X(60).
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-CREATED-TS            PIC X(26).
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-FILLER          PIC X(20).
