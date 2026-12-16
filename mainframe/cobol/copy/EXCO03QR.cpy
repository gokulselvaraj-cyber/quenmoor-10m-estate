      * ==================================================================
      * COPYBOOK : EXCO03QR - GULF OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO03QR.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-APPROVED-FLAG         PIC X.
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-UPDATED-TS            PIC X(26).
           05  EXCO-FILLER          PIC X(19).
