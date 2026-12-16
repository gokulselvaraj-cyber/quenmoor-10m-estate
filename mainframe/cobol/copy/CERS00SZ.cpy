      * ==================================================================
      * COPYBOOK : CERS00SZ - EMEA STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS00SZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERS-APPROVED-FLAG         PIC X.
           05  CERS-QUANTITY              PIC S9(9) COMP.
           05  CERS-VESSEL-NAME           PIC X(40).
           05  CERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERS-BROKER-REF            PIC X(14).
           05  CERS-INSURED-NAME          PIC X(60).
           05  CERS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERS-FILLER          PIC X(27).
