      * ==================================================================
      * COPYBOOK : BORR06ML - AMER1REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR06ML.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(12).
           05  BORR-REMARKS               PIC X(120).
           05  BORR-UPDATED-TS            PIC X(26).
           05  BORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-VOYAGE-REF            PIC X(16).
           05  BORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-FILLER          PIC X(37).
