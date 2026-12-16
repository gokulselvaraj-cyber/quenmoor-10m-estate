      * ==================================================================
      * COPYBOOK : JOUB00WE - EMEA BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB00WE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-CANCELLED-FLAG        PIC X.
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-CREATED-TS            PIC X(26).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-STATUS-CODE           PIC X(3).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUB-CREATED-BY            PIC X(12).
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
