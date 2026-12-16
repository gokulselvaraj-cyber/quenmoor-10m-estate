      * ==================================================================
      * COPYBOOK : LIMM05LE - APAC1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM05LE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-BROKER-REF            PIC X(14).
           05  LIMM-CREATED-BY            PIC X(12).
           05  LIMM-VESSEL-NAME           PIC X(40).
           05  LIMM-EXPIRY-DATE           PIC 9(8).
           05  LIMM-EXPIRY-DATE-R REDEFINES LIMM-EXPIRY-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMM-PRIORITY              PIC S9(9) COMP.
           05  LIMM-CARGO-CLASS           PIC X(4).
           05  LIMM-LIEN-FLAG             PIC X.
           05  LIMM-FILLER          PIC X(18).
