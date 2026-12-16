      * ==================================================================
      * COPYBOOK : CERF05IZ - EMEA1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF05IZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(12).
           05  CERF-PRIORITY              PIC S9(9) COMP.
           05  CERF-REMARKS               PIC X(120).
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERF-LINE-COUNT            PIC S9(9) COMP.
           05  CERF-BROKER-REF            PIC X(14).
           05  CERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERF-UPDATED-TS            PIC X(26).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERF-FILLER          PIC X(27).
