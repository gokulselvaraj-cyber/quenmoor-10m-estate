      * ==================================================================
      * COPYBOOK : WARR038B - IBERIA REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR038B.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(16).
           05  WARR-BROKER-REF            PIC X(14).
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-REMARKS               PIC X(120).
           05  WARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARR-EXPIRY-DATE           PIC 9(8).
           05  WARR-EXPIRY-DATE-R REDEFINES WARR-EXPIRY-DATE.
               10  WARR-YYYY  PIC 9(4).
               10  WARR-MM    PIC 99.
               10  WARR-DD    PIC 99.
           05  WARR-INSURED-NAME          PIC X(60).
           05  WARR-PRIORITY              PIC S9(9) COMP.
           05  WARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-CONTACT-EMAIL         PIC X(80).
           05  WARR-APPROVED-FLAG         PIC X.
           05  WARR-TREATY-REF            PIC X(12).
           05  WARR-QUANTITY              PIC S9(9) COMP.
           05  WARR-FILLER          PIC X(27).
