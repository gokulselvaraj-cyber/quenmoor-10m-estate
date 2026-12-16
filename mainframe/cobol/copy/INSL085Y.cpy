      * ==================================================================
      * COPYBOOK : INSL085Y - GULF1LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL085Y.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-QUANTITY              PIC S9(9) COMP.
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-FILLER          PIC X(38).
