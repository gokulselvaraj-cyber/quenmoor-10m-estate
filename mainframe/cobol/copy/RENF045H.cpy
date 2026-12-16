      * ==================================================================
      * COPYBOOK : RENF045H - BALTIC FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF045H.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(16).
           05  RENF-CONTACT-EMAIL         PIC X(80).
           05  RENF-REMARKS               PIC X(120).
           05  RENF-CANCELLED-FLAG        PIC X.
           05  RENF-PRIORITY              PIC S9(9) COMP.
           05  RENF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-LINE-COUNT            PIC S9(9) COMP.
           05  RENF-TREATY-REF            PIC X(12).
           05  RENF-PERIL-CODE            PIC X(4).
           05  RENF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENF-COUNTRY-CODE          PIC X(2).
           05  RENF-FILLER          PIC X(21).
