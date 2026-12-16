      * ==================================================================
      * COPYBOOK : PORI03Y2 - BALTIC INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI03Y2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(10).
           05  PORI-LIEN-FLAG             PIC X.
           05  PORI-PERIL-CODE            PIC X(4).
           05  PORI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORI-VESSEL-NAME           PIC X(40).
           05  PORI-PRIORITY              PIC S9(9) COMP.
           05  PORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORI-APPROVED-FLAG         PIC X.
           05  PORI-INSURED-NAME          PIC X(60).
           05  PORI-CARGO-CLASS           PIC X(4).
           05  PORI-FILLER          PIC X(18).
