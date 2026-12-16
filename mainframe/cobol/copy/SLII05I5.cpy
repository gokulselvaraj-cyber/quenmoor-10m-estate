      * ==================================================================
      * COPYBOOK : SLII05I5 - EMEA1INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII05I5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(12).
           05  SLII-BROKER-REF            PIC X(14).
           05  SLII-UPDATED-TS            PIC X(26).
           05  SLII-PRIORITY              PIC S9(9) COMP.
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-CREATED-TS            PIC X(26).
           05  SLII-VESSEL-NAME           PIC X(40).
           05  SLII-PERIL-CODE            PIC X(4).
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLII-FILLER          PIC X(21).
