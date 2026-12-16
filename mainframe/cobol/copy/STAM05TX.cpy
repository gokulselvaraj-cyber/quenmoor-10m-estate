      * ==================================================================
      * COPYBOOK : STAM05TX - APAC1MARINE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAM05TX.
           05  STAM-REC-TYPE        PIC X(2).
           05  STAM-STATEMENT-NO          PIC X(12).
           05  STAM-MARINE-REF            PIC X(12).
           05  STAM-EFFECTIVE-DATE        PIC 9(8).
           05  STAM-EFFECTIVE-DATE-R REDEFINES STAM-EFFECTIVE-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-TREATY-REF            PIC X(12).
           05  STAM-EXPIRY-DATE           PIC 9(8).
           05  STAM-EXPIRY-DATE-R REDEFINES STAM-EXPIRY-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-APPROVED-FLAG         PIC X.
           05  STAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAM-REMARKS               PIC X(120).
           05  STAM-CREATED-BY            PIC X(12).
           05  STAM-SETTLEMENT-DATE       PIC 9(8).
           05  STAM-SETTLEMENT-DATE-R REDEFINES STAM-SETTLEMENT-DATE.
               10  STAM-YYYY  PIC 9(4).
               10  STAM-MM    PIC 99.
               10  STAM-DD    PIC 99.
           05  STAM-INSURED-NAME          PIC X(60).
           05  STAM-FILLER          PIC X(37).
