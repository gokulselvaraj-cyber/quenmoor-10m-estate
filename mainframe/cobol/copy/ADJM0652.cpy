      * ==================================================================
      * COPYBOOK : ADJM0652 - AMER1MARINE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJM0652.
           05  ADJM-REC-TYPE        PIC X(2).
           05  ADJM-ADJUSTER-NO           PIC X(12).
           05  ADJM-MARINE-REF            PIC X(16).
           05  ADJM-UPDATED-TS            PIC X(26).
           05  ADJM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJM-CREATED-TS            PIC X(26).
           05  ADJM-INSURED-NAME          PIC X(60).
           05  ADJM-CARGO-CLASS           PIC X(4).
           05  ADJM-CANCELLED-FLAG        PIC X.
           05  ADJM-SETTLEMENT-DATE       PIC 9(8).
           05  ADJM-SETTLEMENT-DATE-R REDEFINES ADJM-SETTLEMENT-DATE.
               10  ADJM-YYYY  PIC 9(4).
               10  ADJM-MM    PIC 99.
               10  ADJM-DD    PIC 99.
           05  ADJM-FILLER          PIC X(30).
