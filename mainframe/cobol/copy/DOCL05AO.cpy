      * ==================================================================
      * COPYBOOK : DOCL05AO - EMEA1LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL05AO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(10).
           05  DOCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCL-CREATED-BY            PIC X(12).
           05  DOCL-APPROVED-FLAG         PIC X.
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-CURRENCY-CODE         PIC X(3).
           05  DOCL-CONTACT-EMAIL         PIC X(80).
           05  DOCL-TREATY-REF            PIC X(12).
           05  DOCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCL-FILLER          PIC X(16).
