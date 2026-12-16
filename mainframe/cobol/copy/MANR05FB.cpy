      * ==================================================================
      * COPYBOOK : MANR05FB - EMEA1REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR05FB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-CONTACT-EMAIL         PIC X(80).
           05  MANR-STATUS-CODE           PIC X(3).
           05  MANR-VESSEL-NAME           PIC X(40).
           05  MANR-PERIL-CODE            PIC X(4).
           05  MANR-REMARKS               PIC X(120).
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-CREATED-TS            PIC X(26).
           05  MANR-CANCELLED-FLAG        PIC X.
           05  MANR-COUNTRY-CODE          PIC X(2).
           05  MANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANR-FILLER          PIC X(39).
