      * ==================================================================
      * COPYBOOK : INSL01HY - APAC LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL01HY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-INSURED-NAME          PIC X(60).
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-FILLER          PIC X(38).
