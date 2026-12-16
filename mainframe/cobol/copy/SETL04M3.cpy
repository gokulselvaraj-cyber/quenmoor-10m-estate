      * ==================================================================
      * COPYBOOK : SETL04M3 - LEVANT LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL04M3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(12).
           05  SETL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETL-PERIL-CODE            PIC X(4).
           05  SETL-CREATED-TS            PIC X(26).
           05  SETL-QUANTITY              PIC S9(9) COMP.
           05  SETL-CONTACT-EMAIL         PIC X(80).
           05  SETL-TREATY-REF            PIC X(12).
           05  SETL-LINE-COUNT            PIC S9(9) COMP.
           05  SETL-BROKER-REF            PIC X(14).
           05  SETL-UPDATED-TS            PIC X(26).
           05  SETL-FILLER          PIC X(19).
