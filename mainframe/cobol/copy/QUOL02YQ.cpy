      * ==================================================================
      * COPYBOOK : QUOL02YQ - IBERIA LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL02YQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(16).
           05  QUOL-LIEN-FLAG             PIC X.
           05  QUOL-TREATY-REF            PIC X(12).
           05  QUOL-QUANTITY              PIC S9(9) COMP.
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-COUNTRY-CODE          PIC X(2).
           05  QUOL-PRIORITY              PIC S9(9) COMP.
           05  QUOL-BROKER-REF            PIC X(14).
           05  QUOL-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOL-STATUS-CODE           PIC X(3).
           05  QUOL-FILLER          PIC X(18).
