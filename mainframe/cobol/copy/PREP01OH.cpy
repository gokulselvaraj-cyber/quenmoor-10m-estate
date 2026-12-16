      * ==================================================================
      * COPYBOOK : PREP01OH - AMER PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP01OH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-STATUS-CODE           PIC X(3).
           05  PREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREP-INSURED-NAME          PIC X(60).
           05  PREP-CARGO-CLASS           PIC X(4).
           05  PREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-APPROVED-FLAG         PIC X.
           05  PREP-CREATED-BY            PIC X(12).
           05  PREP-FILLER          PIC X(33).
