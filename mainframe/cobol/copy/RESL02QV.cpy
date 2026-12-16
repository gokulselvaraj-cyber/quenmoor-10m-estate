      * ==================================================================
      * COPYBOOK : RESL02QV - NORDIC LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL02QV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-VESSEL-NAME           PIC X(40).
           05  RESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-TREATY-REF            PIC X(12).
           05  RESL-CANCELLED-FLAG        PIC X.
           05  RESL-EXPIRY-DATE           PIC 9(8).
           05  RESL-EXPIRY-DATE-R REDEFINES RESL-EXPIRY-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-FILLER          PIC X(23).
