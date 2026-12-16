      * ==================================================================
      * COPYBOOK : DOCL01YO - AMER LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL01YO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-EXPIRY-DATE           PIC 9(8).
           05  DOCL-EXPIRY-DATE-R REDEFINES DOCL-EXPIRY-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-VESSEL-NAME           PIC X(40).
           05  DOCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-APPROVED-FLAG         PIC X.
           05  DOCL-COUNTRY-CODE          PIC X(2).
           05  DOCL-CONTACT-EMAIL         PIC X(80).
           05  DOCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCL-EFFECTIVE-DATE        PIC 9(8).
           05  DOCL-EFFECTIVE-DATE-R REDEFINES DOCL-EFFECTIVE-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-FILLER          PIC X(16).
