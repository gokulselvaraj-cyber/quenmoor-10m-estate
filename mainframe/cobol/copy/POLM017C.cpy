      * ==================================================================
      * COPYBOOK : POLM017C - APAC MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM017C.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(16).
           05  POLM-CANCELLED-FLAG        PIC X.
           05  POLM-CREATED-BY            PIC X(12).
           05  POLM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-TREATY-REF            PIC X(12).
           05  POLM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLM-LINE-COUNT            PIC S9(9) COMP.
           05  POLM-SURVEYOR-REF          PIC X(12).
           05  POLM-BROKER-REF            PIC X(14).
           05  POLM-CONTACT-EMAIL         PIC X(80).
           05  POLM-UPDATED-TS            PIC X(26).
           05  POLM-INSURED-NAME          PIC X(60).
           05  POLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLM-FILLER          PIC X(16).
