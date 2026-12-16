      * ==================================================================
      * COPYBOOK : LIMI07B2 - IBERIA1INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI07B2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(12).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMI-PERIL-CODE            PIC X(4).
           05  LIMI-CREATED-BY            PIC X(12).
           05  LIMI-CANCELLED-FLAG        PIC X.
           05  LIMI-COUNTRY-CODE          PIC X(2).
           05  LIMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMI-PORT-OF-LOADING       PIC X(5).
           05  LIMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-TREATY-REF            PIC X(12).
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-FILLER          PIC X(30).
