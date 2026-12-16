      * ==================================================================
      * COPYBOOK : JOUM000Q - MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM000Q.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(16).
           05  JOUM-COUNTRY-CODE          PIC X(2).
           05  JOUM-CREATED-TS            PIC X(26).
           05  JOUM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-STATUS-CODE           PIC X(3).
           05  JOUM-APPROVED-FLAG         PIC X.
           05  JOUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUM-FILLER          PIC X(18).
