      * ==================================================================
      * COPYBOOK : ADJR04R2 - LEVANT REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR04R2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(10).
           05  ADJR-LINE-COUNT            PIC S9(9) COMP.
           05  ADJR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-APPROVED-FLAG         PIC X.
           05  ADJR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJR-CONTACT-EMAIL         PIC X(80).
           05  ADJR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-VOYAGE-REF            PIC X(16).
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-PRIORITY              PIC S9(9) COMP.
           05  ADJR-FILLER          PIC X(30).
