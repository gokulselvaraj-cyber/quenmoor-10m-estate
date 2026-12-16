      * ==================================================================
      * COPYBOOK : LIMI03F2 - GULF INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI03F2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(16).
           05  LIMI-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-CARGO-CLASS           PIC X(4).
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-SURVEYOR-REF          PIC X(12).
           05  LIMI-PERIL-CODE            PIC X(4).
           05  LIMI-LIEN-FLAG             PIC X.
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMI-CONTACT-EMAIL         PIC X(80).
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-FILLER          PIC X(30).
