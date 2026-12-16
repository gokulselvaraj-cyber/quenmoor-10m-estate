      * ==================================================================
      * COPYBOOK : PERB0407 - BALTIC BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB0407.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(12).
           05  PERB-SURVEYOR-REF          PIC X(12).
           05  PERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERB-INSURED-NAME          PIC X(60).
           05  PERB-UPDATED-TS            PIC X(26).
           05  PERB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERB-QUANTITY              PIC S9(9) COMP.
           05  PERB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERB-CANCELLED-FLAG        PIC X.
           05  PERB-PRIORITY              PIC S9(9) COMP.
           05  PERB-FILLER          PIC X(23).
