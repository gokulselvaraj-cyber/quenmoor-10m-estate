      * ==================================================================
      * COPYBOOK : LINM036U - IBERIA MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM036U.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-UPDATED-TS            PIC X(26).
           05  LINM-VESSEL-NAME           PIC X(40).
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-LINE-COUNT            PIC S9(9) COMP.
           05  LINM-APPROVED-FLAG         PIC X.
           05  LINM-CARGO-CLASS           PIC X(4).
           05  LINM-CONTACT-EMAIL         PIC X(80).
           05  LINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINM-CREATED-TS            PIC X(26).
           05  LINM-FILLER          PIC X(22).
