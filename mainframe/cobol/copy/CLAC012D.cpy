      * ==================================================================
      * COPYBOOK : CLAC012D - EMEA CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC012D.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-LINE-COUNT            PIC S9(9) COMP.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-FILLER          PIC X(29).
