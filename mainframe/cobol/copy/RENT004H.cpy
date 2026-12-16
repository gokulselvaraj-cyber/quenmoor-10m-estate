      * ==================================================================
      * COPYBOOK : RENT004H - TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT004H.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(16).
           05  RENT-SURVEYOR-REF          PIC X(12).
           05  RENT-APPROVED-FLAG         PIC X.
           05  RENT-STATUS-CODE           PIC X(3).
           05  RENT-UPDATED-TS            PIC X(26).
           05  RENT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-LINE-COUNT            PIC S9(9) COMP.
           05  RENT-CONTACT-EMAIL         PIC X(80).
           05  RENT-FILLER          PIC X(33).
