      * ==================================================================
      * COPYBOOK : ADJP07E2 - IBERIA1PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP07E2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(16).
           05  ADJP-PORT-OF-LOADING       PIC X(5).
           05  ADJP-INSURED-NAME          PIC X(60).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-SURVEYOR-REF          PIC X(12).
           05  ADJP-VOYAGE-REF            PIC X(16).
           05  ADJP-CONTACT-EMAIL         PIC X(80).
           05  ADJP-CARGO-CLASS           PIC X(4).
           05  ADJP-FILLER          PIC X(18).
