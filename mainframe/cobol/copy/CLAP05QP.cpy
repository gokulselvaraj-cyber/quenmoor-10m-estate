      * ==================================================================
      * COPYBOOK : CLAP05QP - APAC1PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP05QP.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(12).
           05  CLAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAP-CANCELLED-FLAG        PIC X.
           05  CLAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAP-CARGO-CLASS           PIC X(4).
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-TREATY-REF            PIC X(12).
           05  CLAP-FILLER          PIC X(17).
