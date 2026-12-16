      * ==================================================================
      * COPYBOOK : ALLI01XY - AMER INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI01XY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-UPDATED-TS            PIC X(26).
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-CURRENCY-CODE         PIC X(3).
           05  ALLI-STATUS-CODE           PIC X(3).
           05  ALLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLI-BROKER-REF            PIC X(14).
           05  ALLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
