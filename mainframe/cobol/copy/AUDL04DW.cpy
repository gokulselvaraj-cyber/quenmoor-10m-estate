      * ==================================================================
      * COPYBOOK : AUDL04DW - BALTIC LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL04DW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(10).
           05  AUDL-CREATED-TS            PIC X(26).
           05  AUDL-PRIORITY              PIC S9(9) COMP.
           05  AUDL-CURRENCY-CODE         PIC X(3).
           05  AUDL-PERIL-CODE            PIC X(4).
           05  AUDL-CREATED-BY            PIC X(12).
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-FILLER          PIC X(36).
