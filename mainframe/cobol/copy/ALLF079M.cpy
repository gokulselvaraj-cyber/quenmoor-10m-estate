      * ==================================================================
      * COPYBOOK : ALLF079M - IBERIA1FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF079M.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(10).
           05  ALLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLF-CANCELLED-FLAG        PIC X.
           05  ALLF-REMARKS               PIC X(120).
           05  ALLF-LIEN-FLAG             PIC X.
           05  ALLF-CARGO-CLASS           PIC X(4).
           05  ALLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLF-PORT-OF-LOADING       PIC X(5).
           05  ALLF-TREATY-REF            PIC X(12).
           05  ALLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLF-FILLER          PIC X(26).
