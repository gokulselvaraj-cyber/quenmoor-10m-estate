      * ==================================================================
      * COPYBOOK : SURO0204 - AMER OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO0204.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(16).
           05  SURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-CURRENCY-CODE         PIC X(3).
           05  SURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURO-VESSEL-NAME           PIC X(40).
           05  SURO-STATUS-CODE           PIC X(3).
           05  SURO-COUNTRY-CODE          PIC X(2).
           05  SURO-QUANTITY              PIC S9(9) COMP.
           05  SURO-FILLER          PIC X(20).
