      * ==================================================================
      * COPYBOOK : CLAR04RP - LEVANT REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR04RP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-EFFECTIVE-DATE        PIC 9(8).
           05  CLAR-EFFECTIVE-DATE-R REDEFINES CLAR-EFFECTIVE-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-INSURED-NAME          PIC X(60).
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-VOYAGE-REF            PIC X(16).
           05  CLAR-CANCELLED-FLAG        PIC X.
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAR-FILLER          PIC X(29).
