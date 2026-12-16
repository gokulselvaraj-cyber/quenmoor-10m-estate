      * ==================================================================
      * COPYBOOK : RENL016T - APAC LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL016T.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(10).
           05  RENL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENL-VESSEL-NAME           PIC X(40).
           05  RENL-PRIORITY              PIC S9(9) COMP.
           05  RENL-QUANTITY              PIC S9(9) COMP.
           05  RENL-CANCELLED-FLAG        PIC X.
           05  RENL-SURVEYOR-REF          PIC X(12).
           05  RENL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENL-FILLER          PIC X(21).
