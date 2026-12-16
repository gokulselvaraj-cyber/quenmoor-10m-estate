      * ==================================================================
      * COPYBOOK : SURP0664 - AMER1PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP0664.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(12).
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-PERIL-CODE            PIC X(4).
           05  SURP-QUANTITY              PIC S9(9) COMP.
           05  SURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURP-CONTACT-EMAIL         PIC X(80).
           05  SURP-REMARKS               PIC X(120).
           05  SURP-VESSEL-NAME           PIC X(40).
           05  SURP-UPDATED-TS            PIC X(26).
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
