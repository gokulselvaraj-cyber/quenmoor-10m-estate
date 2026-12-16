      * ==================================================================
      * COPYBOOK : INSO00MA - EMEA OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO00MA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-FILLER          PIC X(26).
