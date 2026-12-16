      * ==================================================================
      * COPYBOOK : EXCR05X1 - APAC1REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR05X1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-PRIORITY              PIC S9(9) COMP.
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(29).
