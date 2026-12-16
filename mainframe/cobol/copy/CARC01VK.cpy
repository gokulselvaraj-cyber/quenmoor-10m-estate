      * ==================================================================
      * COPYBOOK : CARC01VK - AMER CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC01VK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(16).
           05  CARC-REMARKS               PIC X(120).
           05  CARC-VOYAGE-REF            PIC X(16).
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-INSURED-NAME          PIC X(60).
           05  CARC-CONTACT-EMAIL         PIC X(80).
           05  CARC-CARGO-CLASS           PIC X(4).
           05  CARC-SURVEYOR-REF          PIC X(12).
           05  CARC-FILLER          PIC X(24).
