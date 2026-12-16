      * ==================================================================
      * COPYBOOK : DOCP0590 - EMEA1PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP0590.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(10).
           05  DOCP-TREATY-REF            PIC X(12).
           05  DOCP-PRIORITY              PIC S9(9) COMP.
           05  DOCP-SURVEYOR-REF          PIC X(12).
           05  DOCP-CONTACT-EMAIL         PIC X(80).
           05  DOCP-EFFECTIVE-DATE        PIC 9(8).
           05  DOCP-EFFECTIVE-DATE-R REDEFINES DOCP-EFFECTIVE-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-BROKER-REF            PIC X(14).
           05  DOCP-REMARKS               PIC X(120).
           05  DOCP-UPDATED-TS            PIC X(26).
           05  DOCP-FILLER          PIC X(28).
