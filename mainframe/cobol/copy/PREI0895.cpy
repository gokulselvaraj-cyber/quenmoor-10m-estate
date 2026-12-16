      * ==================================================================
      * COPYBOOK : PREI0895 - GULF1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI0895.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-CURRENCY-CODE         PIC X(3).
           05  PREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREI-CREATED-BY            PIC X(12).
           05  PREI-CANCELLED-FLAG        PIC X.
           05  PREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREI-PERIL-CODE            PIC X(4).
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-VESSEL-NAME           PIC X(40).
           05  PREI-INSURED-NAME          PIC X(60).
           05  PREI-FILLER          PIC X(33).
