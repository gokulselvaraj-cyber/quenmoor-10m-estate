      * ==================================================================
      * COPYBOOK : CURF01GF - APAC FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF01GF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(12).
           05  CURF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURF-CANCELLED-FLAG        PIC X.
           05  CURF-LIEN-FLAG             PIC X.
           05  CURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURF-PERIL-CODE            PIC X(4).
           05  CURF-BROKER-REF            PIC X(14).
           05  CURF-QUANTITY              PIC S9(9) COMP.
           05  CURF-FILLER          PIC X(31).
