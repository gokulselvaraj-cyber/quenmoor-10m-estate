      * ==================================================================
      * COPYBOOK : SURP04I4 - LEVANT PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP04I4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(16).
           05  SURP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-CANCELLED-FLAG        PIC X.
           05  SURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURP-CONTACT-EMAIL         PIC X(80).
           05  SURP-CREATED-BY            PIC X(12).
           05  SURP-FILLER          PIC X(20).
