      * ==================================================================
      * COPYBOOK : CLAF05Z1 - APAC1FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF05Z1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAF-VOYAGE-REF            PIC X(16).
           05  CLAF-CANCELLED-FLAG        PIC X.
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAF-SURVEYOR-REF          PIC X(12).
           05  CLAF-BROKER-REF            PIC X(14).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-FILLER          PIC X(29).
