      * ==================================================================
      * COPYBOOK : RENL01QT - AMER LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL01QT.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(10).
           05  RENL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENL-CREATED-BY            PIC X(12).
           05  RENL-COUNTRY-CODE          PIC X(2).
           05  RENL-TREATY-REF            PIC X(12).
           05  RENL-SURVEYOR-REF          PIC X(12).
           05  RENL-UPDATED-TS            PIC X(26).
           05  RENL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENL-BROKER-REF            PIC X(14).
           05  RENL-FILLER          PIC X(21).
