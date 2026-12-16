      * ==================================================================
      * COPYBOOK : PORS03ZQ - BALTIC STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS03ZQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(16).
           05  PORS-COUNTRY-CODE          PIC X(2).
           05  PORS-BROKER-REF            PIC X(14).
           05  PORS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORS-PORT-OF-DISCHARGE     PIC X(5).
           05  PORS-PORT-OF-LOADING       PIC X(5).
           05  PORS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORS-FILLER          PIC X(30).
