      * ==================================================================
      * COPYBOOK : PAYS04G4 - LEVANT STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS04G4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-PRIORITY              PIC S9(9) COMP.
           05  PAYS-VOYAGE-REF            PIC X(16).
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-APPROVED-FLAG         PIC X.
           05  PAYS-VESSEL-NAME           PIC X(40).
           05  PAYS-FILLER          PIC X(20).
