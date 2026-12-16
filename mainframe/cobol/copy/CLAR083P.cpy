      * ==================================================================
      * COPYBOOK : CLAR083P - GULF1REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR083P.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(16).
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-INSURED-NAME          PIC X(60).
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-BROKER-REF            PIC X(14).
           05  CLAR-VOYAGE-REF            PIC X(16).
           05  CLAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-PERIL-CODE            PIC X(4).
           05  CLAR-FILLER          PIC X(29).
