      * ==================================================================
      * COPYBOOK : PAYS0644 - AMER1STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS0644.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(12).
           05  PAYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYS-PRIORITY              PIC S9(9) COMP.
           05  PAYS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYS-TREATY-REF            PIC X(12).
           05  PAYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYS-LIEN-FLAG             PIC X.
           05  PAYS-REMARKS               PIC X(120).
           05  PAYS-SURVEYOR-REF          PIC X(12).
           05  PAYS-FILLER          PIC X(20).
