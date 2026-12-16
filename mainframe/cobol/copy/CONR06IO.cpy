      * ==================================================================
      * COPYBOOK : CONR06IO - AMER1REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR06IO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-LINE-COUNT            PIC S9(9) COMP.
           05  CONR-CANCELLED-FLAG        PIC X.
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-LIEN-FLAG             PIC X.
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONR-FILLER          PIC X(16).
