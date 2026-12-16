      * ==================================================================
      * COPYBOOK : INSM02FA - NORDIC MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM02FA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-UPDATED-TS            PIC X(26).
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-FILLER          PIC X(38).
