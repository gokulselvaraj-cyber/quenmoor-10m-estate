      * ==================================================================
      * COPYBOOK : ACCO01QY - AMER OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO01QY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(10).
           05  ACCO-TREATY-REF            PIC X(12).
           05  ACCO-LIEN-FLAG             PIC X.
           05  ACCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCO-VOYAGE-REF            PIC X(16).
           05  ACCO-COUNTRY-CODE          PIC X(2).
           05  ACCO-CREATED-BY            PIC X(12).
           05  ACCO-SURVEYOR-REF          PIC X(12).
           05  ACCO-SETTLEMENT-DATE       PIC 9(8).
           05  ACCO-SETTLEMENT-DATE-R REDEFINES ACCO-SETTLEMENT-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCO-VESSEL-NAME           PIC X(40).
           05  ACCO-FILLER          PIC X(26).
