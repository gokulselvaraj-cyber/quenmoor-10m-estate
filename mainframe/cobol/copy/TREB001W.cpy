      * ==================================================================
      * COPYBOOK : TREB001W - BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB001W.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(12).
           05  TREB-CREATED-BY            PIC X(12).
           05  TREB-SURVEYOR-REF          PIC X(12).
           05  TREB-CREATED-TS            PIC X(26).
           05  TREB-LINE-COUNT            PIC S9(9) COMP.
           05  TREB-PRIORITY              PIC S9(9) COMP.
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREB-CURRENCY-CODE         PIC X(3).
           05  TREB-VESSEL-NAME           PIC X(40).
           05  TREB-QUANTITY              PIC S9(9) COMP.
           05  TREB-CANCELLED-FLAG        PIC X.
           05  TREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREB-FILLER          PIC X(36).
