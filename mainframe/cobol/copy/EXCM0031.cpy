      * ==================================================================
      * COPYBOOK : EXCM0031 - MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM0031.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-EFFECTIVE-DATE        PIC 9(8).
           05  EXCM-EFFECTIVE-DATE-R REDEFINES EXCM-EFFECTIVE-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-CREATED-TS            PIC X(26).
           05  EXCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCM-VESSEL-NAME           PIC X(40).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(29).
