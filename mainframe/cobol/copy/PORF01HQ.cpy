      * ==================================================================
      * COPYBOOK : PORF01HQ - APAC FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF01HQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(10).
           05  PORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORF-LIEN-FLAG             PIC X.
           05  PORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORF-PERIL-CODE            PIC X(4).
           05  PORF-BROKER-REF            PIC X(14).
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORF-FILLER          PIC X(30).
