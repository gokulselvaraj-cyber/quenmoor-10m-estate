      * ==================================================================
      * COPYBOOK : ALLF051M - EMEA1FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF051M.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(10).
           05  ALLF-UPDATED-TS            PIC X(26).
           05  ALLF-STATUS-CODE           PIC X(3).
           05  ALLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLF-CONTACT-EMAIL         PIC X(80).
           05  ALLF-EXPIRY-DATE           PIC 9(8).
           05  ALLF-EXPIRY-DATE-R REDEFINES ALLF-EXPIRY-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-CREATED-BY            PIC X(12).
           05  ALLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLF-TREATY-REF            PIC X(12).
           05  ALLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLF-CREATED-TS            PIC X(26).
           05  ALLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLF-FILLER          PIC X(26).
