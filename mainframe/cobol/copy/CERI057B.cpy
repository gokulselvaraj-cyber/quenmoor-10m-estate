      * ==================================================================
      * COPYBOOK : CERI057B - EMEA1INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI057B.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-UPDATED-TS            PIC X(26).
           05  CERI-REMARKS               PIC X(120).
           05  CERI-STATUS-CODE           PIC X(3).
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-CONTACT-EMAIL         PIC X(80).
           05  CERI-CREATED-BY            PIC X(12).
           05  CERI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERI-FILLER          PIC X(39).
