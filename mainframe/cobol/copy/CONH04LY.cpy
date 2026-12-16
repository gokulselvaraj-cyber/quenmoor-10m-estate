      * ==================================================================
      * COPYBOOK : CONH04LY - LEVANT HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH04LY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-SURVEYOR-REF          PIC X(12).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-FILLER          PIC X(38).
