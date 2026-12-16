      * ==================================================================
      * COPYBOOK : INST06A4 - AMER1TRANSIT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST06A4.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSTALMENT-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-TREATY-REF            PIC X(12).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-INSURED-NAME          PIC X(60).
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-CREATED-BY            PIC X(12).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-FILLER          PIC X(20).
