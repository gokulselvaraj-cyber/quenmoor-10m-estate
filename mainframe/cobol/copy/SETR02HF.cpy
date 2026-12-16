      * ==================================================================
      * COPYBOOK : SETR02HF - NORDIC REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR02HF.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(16).
           05  SETR-REMARKS               PIC X(120).
           05  SETR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-VESSEL-NAME           PIC X(40).
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-CONTACT-EMAIL         PIC X(80).
           05  SETR-PERIL-CODE            PIC X(4).
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-FILLER          PIC X(19).
