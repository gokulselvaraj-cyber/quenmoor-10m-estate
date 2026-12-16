      * ==================================================================
      * COPYBOOK : RATC04U4 - LEVANT CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC04U4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(10).
           05  RATC-QUANTITY              PIC S9(9) COMP.
           05  RATC-STATUS-CODE           PIC X(3).
           05  RATC-TREATY-REF            PIC X(12).
           05  RATC-VESSEL-NAME           PIC X(40).
           05  RATC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATC-CONTACT-EMAIL         PIC X(80).
           05  RATC-PRIORITY              PIC S9(9) COMP.
           05  RATC-APPROVED-FLAG         PIC X.
           05  RATC-SURVEYOR-REF          PIC X(12).
           05  RATC-FILLER          PIC X(20).
