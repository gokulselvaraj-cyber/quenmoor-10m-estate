      * ==================================================================
      * COPYBOOK : RECB00M8 - EMEA BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB00M8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(10).
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-REMARKS               PIC X(120).
           05  RECB-CANCELLED-FLAG        PIC X.
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-LIEN-FLAG             PIC X.
           05  RECB-FILLER          PIC X(24).
