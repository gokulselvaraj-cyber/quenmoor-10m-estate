      * ==================================================================
      * COPYBOOK : LINH04T6 - LEVANT HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH04T6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(12).
           05  LINH-INSURED-NAME          PIC X(60).
           05  LINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINH-QUANTITY              PIC S9(9) COMP.
           05  LINH-REMARKS               PIC X(120).
           05  LINH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINH-UPDATED-TS            PIC X(26).
           05  LINH-SURVEYOR-REF          PIC X(12).
           05  LINH-LIEN-FLAG             PIC X.
           05  LINH-FILLER          PIC X(34).
