      * ==================================================================
      * COPYBOOK : DOCP04P0 - LEVANT PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP04P0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCP-EXPIRY-DATE           PIC 9(8).
           05  DOCP-EXPIRY-DATE-R REDEFINES DOCP-EXPIRY-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-COUNTRY-CODE          PIC X(2).
           05  DOCP-BROKER-REF            PIC X(14).
           05  DOCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCP-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCP-CREATED-BY            PIC X(12).
           05  DOCP-FILLER          PIC X(28).
