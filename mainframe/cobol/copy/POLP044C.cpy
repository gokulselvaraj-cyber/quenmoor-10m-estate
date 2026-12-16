      * ==================================================================
      * COPYBOOK : POLP044C - BALTIC PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP044C.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(12).
           05  POLP-SURVEYOR-REF          PIC X(12).
           05  POLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLP-LINE-COUNT            PIC S9(9) COMP.
           05  POLP-CREATED-TS            PIC X(26).
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-CREATED-BY            PIC X(12).
           05  POLP-VESSEL-NAME           PIC X(40).
           05  POLP-STATUS-CODE           PIC X(3).
           05  POLP-FILLER          PIC X(28).
