      * ==================================================================
      * COPYBOOK : PERT05KV - APAC1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT05KV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(16).
           05  PERT-QUANTITY              PIC S9(9) COMP.
           05  PERT-UPDATED-TS            PIC X(26).
           05  PERT-APPROVED-FLAG         PIC X.
           05  PERT-SURVEYOR-REF          PIC X(12).
           05  PERT-CARGO-CLASS           PIC X(4).
           05  PERT-CONTACT-EMAIL         PIC X(80).
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERT-TREATY-REF            PIC X(12).
           05  PERT-FILLER          PIC X(23).
