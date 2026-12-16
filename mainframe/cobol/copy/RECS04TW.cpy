      * ==================================================================
      * COPYBOOK : RECS04TW - LEVANT STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS04TW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECS-SURVEYOR-REF          PIC X(12).
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CARGO-CLASS           PIC X(4).
           05  RECS-COUNTRY-CODE          PIC X(2).
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-STATUS-CODE           PIC X(3).
           05  RECS-FILLER          PIC X(36).
