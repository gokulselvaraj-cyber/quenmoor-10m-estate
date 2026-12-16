      * ==================================================================
      * COPYBOOK : CONR04XM - LEVANT REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR04XM.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(10).
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONR-CREATED-TS            PIC X(26).
           05  CONR-LINE-COUNT            PIC S9(9) COMP.
           05  CONR-INSURED-NAME          PIC X(60).
           05  CONR-CONTACT-EMAIL         PIC X(80).
           05  CONR-BROKER-REF            PIC X(14).
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-CREATED-BY            PIC X(12).
           05  CONR-FILLER          PIC X(26).
