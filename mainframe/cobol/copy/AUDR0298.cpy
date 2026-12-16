      * ==================================================================
      * COPYBOOK : AUDR0298 - NORDIC REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR0298.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(16).
           05  AUDR-REMARKS               PIC X(120).
           05  AUDR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDR-CREATED-TS            PIC X(26).
           05  AUDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDR-INSURED-NAME          PIC X(60).
           05  AUDR-SURVEYOR-REF          PIC X(12).
           05  AUDR-APPROVED-FLAG         PIC X.
           05  AUDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDR-UPDATED-TS            PIC X(26).
           05  AUDR-EXPIRY-DATE           PIC 9(8).
           05  AUDR-EXPIRY-DATE-R REDEFINES AUDR-EXPIRY-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-VOYAGE-REF            PIC X(16).
           05  AUDR-FILLER          PIC X(36).
