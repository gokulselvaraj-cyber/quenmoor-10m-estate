      * ==================================================================
      * COPYBOOK : SURP00M4 - EMEA PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP00M4.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(10).
           05  SURP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURP-STATUS-CODE           PIC X(3).
           05  SURP-CURRENCY-CODE         PIC X(3).
           05  SURP-VESSEL-NAME           PIC X(40).
           05  SURP-CREATED-TS            PIC X(26).
           05  SURP-BROKER-REF            PIC X(14).
           05  SURP-UPDATED-TS            PIC X(26).
           05  SURP-CARGO-CLASS           PIC X(4).
           05  SURP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURP-CANCELLED-FLAG        PIC X.
           05  SURP-SURVEYOR-REF          PIC X(12).
           05  SURP-LINE-COUNT            PIC S9(9) COMP.
           05  SURP-FILLER          PIC X(20).
