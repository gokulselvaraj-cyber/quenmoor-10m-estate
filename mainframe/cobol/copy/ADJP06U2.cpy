      * ==================================================================
      * COPYBOOK : ADJP06U2 - NORDIC1PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP06U2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(16).
           05  ADJP-BROKER-REF            PIC X(14).
           05  ADJP-CREATED-TS            PIC X(26).
           05  ADJP-PRIORITY              PIC S9(9) COMP.
           05  ADJP-SURVEYOR-REF          PIC X(12).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-TREATY-REF            PIC X(12).
           05  ADJP-COUNTRY-CODE          PIC X(2).
           05  ADJP-CONTACT-EMAIL         PIC X(80).
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-VESSEL-NAME           PIC X(40).
           05  ADJP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJP-CANCELLED-FLAG        PIC X.
           05  ADJP-FILLER          PIC X(18).
