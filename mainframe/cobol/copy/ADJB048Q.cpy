      * ==================================================================
      * COPYBOOK : ADJB048Q - BALTIC BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB048Q.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(10).
           05  ADJB-LIEN-FLAG             PIC X.
           05  ADJB-UPDATED-TS            PIC X(26).
           05  ADJB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJB-SURVEYOR-REF          PIC X(12).
           05  ADJB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJB-SETTLEMENT-DATE       PIC 9(8).
           05  ADJB-SETTLEMENT-DATE-R REDEFINES ADJB-SETTLEMENT-DATE.
               10  ADJB-YYYY  PIC 9(4).
               10  ADJB-MM    PIC 99.
               10  ADJB-DD    PIC 99.
           05  ADJB-STATUS-CODE           PIC X(3).
           05  ADJB-COUNTRY-CODE          PIC X(2).
           05  ADJB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJB-EFFECTIVE-DATE        PIC 9(8).
           05  ADJB-EFFECTIVE-DATE-R REDEFINES ADJB-EFFECTIVE-DATE.
               10  ADJB-YYYY  PIC 9(4).
               10  ADJB-MM    PIC 99.
               10  ADJB-DD    PIC 99.
           05  ADJB-FILLER          PIC X(18).
