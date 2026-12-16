      * ==================================================================
      * COPYBOOK : BORP00DL - PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP00DL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(12).
           05  BORP-CANCELLED-FLAG        PIC X.
           05  BORP-CONTACT-EMAIL         PIC X(80).
           05  BORP-VOYAGE-REF            PIC X(16).
           05  BORP-INSURED-NAME          PIC X(60).
           05  BORP-BROKER-REF            PIC X(14).
           05  BORP-REMARKS               PIC X(120).
           05  BORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORP-FILLER          PIC X(25).
