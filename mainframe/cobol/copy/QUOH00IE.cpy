      * ==================================================================
      * COPYBOOK : QUOH00IE - HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH00IE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(12).
           05  QUOH-CANCELLED-FLAG        PIC X.
           05  QUOH-VOYAGE-REF            PIC X(16).
           05  QUOH-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOH-SURVEYOR-REF          PIC X(12).
           05  QUOH-TREATY-REF            PIC X(12).
           05  QUOH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOH-LIEN-FLAG             PIC X.
           05  QUOH-UPDATED-TS            PIC X(26).
           05  QUOH-STATUS-CODE           PIC X(3).
           05  QUOH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-VESSEL-NAME           PIC X(40).
           05  QUOH-FILLER          PIC X(30).
