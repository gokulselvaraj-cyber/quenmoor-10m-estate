      * ==================================================================
      * COPYBOOK : ALLR012A - EMEA REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR012A.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(16).
           05  ALLR-TREATY-REF            PIC X(12).
           05  ALLR-CREATED-BY            PIC X(12).
           05  ALLR-CURRENCY-CODE         PIC X(3).
           05  ALLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLR-BROKER-REF            PIC X(14).
           05  ALLR-QUANTITY              PIC S9(9) COMP.
           05  ALLR-CONTACT-EMAIL         PIC X(80).
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-LINE-COUNT            PIC S9(9) COMP.
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-FILLER          PIC X(26).
