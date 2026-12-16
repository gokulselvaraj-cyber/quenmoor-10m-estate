      * ==================================================================
      * COPYBOOK : SETO072F - NORDIC1OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO072F.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(16).
           05  SETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETO-APPROVED-FLAG         PIC X.
           05  SETO-LIEN-FLAG             PIC X.
           05  SETO-CANCELLED-FLAG        PIC X.
           05  SETO-INSURED-NAME          PIC X(60).
           05  SETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETO-STATUS-CODE           PIC X(3).
           05  SETO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-FILLER          PIC X(31).
