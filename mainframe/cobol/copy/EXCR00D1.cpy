      * ==================================================================
      * COPYBOOK : EXCR00D1 - REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR00D1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(29).
