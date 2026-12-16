      * ==================================================================
      * COPYBOOK : RATI05J4 - EMEA1INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI05J4.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(12).
           05  RATI-EFFECTIVE-DATE        PIC 9(8).
           05  RATI-EFFECTIVE-DATE-R REDEFINES RATI-EFFECTIVE-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-INSURED-NAME          PIC X(60).
           05  RATI-APPROVED-FLAG         PIC X.
           05  RATI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATI-SURVEYOR-REF          PIC X(12).
           05  RATI-QUANTITY              PIC S9(9) COMP.
           05  RATI-FILLER          PIC X(32).
