      * ==================================================================
      * COPYBOOK : BORF065X - AMER1FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF065X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(16).
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-SURVEYOR-REF          PIC X(12).
           05  BORF-CARGO-CLASS           PIC X(4).
           05  BORF-APPROVED-FLAG         PIC X.
           05  BORF-CURRENCY-CODE         PIC X(3).
           05  BORF-CONTACT-EMAIL         PIC X(80).
           05  BORF-VESSEL-NAME           PIC X(40).
           05  BORF-TREATY-REF            PIC X(12).
           05  BORF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-FILLER          PIC X(37).
