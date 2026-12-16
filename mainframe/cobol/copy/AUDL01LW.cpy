      * ==================================================================
      * COPYBOOK : AUDL01LW - APAC LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL01LW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(10).
           05  AUDL-APPROVED-FLAG         PIC X.
           05  AUDL-COUNTRY-CODE          PIC X(2).
           05  AUDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDL-BROKER-REF            PIC X(14).
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-TREATY-REF            PIC X(12).
           05  AUDL-CURRENCY-CODE         PIC X(3).
           05  AUDL-PERIL-CODE            PIC X(4).
           05  AUDL-FILLER          PIC X(36).
