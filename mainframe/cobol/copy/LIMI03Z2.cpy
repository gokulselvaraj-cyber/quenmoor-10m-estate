      * ==================================================================
      * COPYBOOK : LIMI03Z2 - BALTIC INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI03Z2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(12).
           05  LIMI-VOYAGE-REF            PIC X(16).
           05  LIMI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-CREATED-TS            PIC X(26).
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-TREATY-REF            PIC X(12).
           05  LIMI-SURVEYOR-REF          PIC X(12).
           05  LIMI-QUANTITY              PIC S9(9) COMP.
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-FILLER          PIC X(30).
