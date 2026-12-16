      * ==================================================================
      * COPYBOOK : ALLF04HM - LEVANT FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF04HM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(16).
           05  ALLF-CURRENCY-CODE         PIC X(3).
           05  ALLF-BROKER-REF            PIC X(14).
           05  ALLF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLF-CARGO-CLASS           PIC X(4).
           05  ALLF-LIEN-FLAG             PIC X.
           05  ALLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLF-APPROVED-FLAG         PIC X.
           05  ALLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLF-FILLER          PIC X(26).
