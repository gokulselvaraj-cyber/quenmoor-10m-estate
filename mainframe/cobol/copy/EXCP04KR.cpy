      * ==================================================================
      * COPYBOOK : EXCP04KR - LEVANT PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP04KR.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-UPDATED-TS            PIC X(26).
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-CONTACT-EMAIL         PIC X(80).
           05  EXCP-CREATED-BY            PIC X(12).
           05  EXCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCP-PRIORITY              PIC S9(9) COMP.
           05  EXCP-PERIL-CODE            PIC X(4).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-FILLER          PIC X(19).
