      * ==================================================================
      * COPYBOOK : BINL02CS - NORDIC LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL02CS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(10).
           05  BINL-VESSEL-NAME           PIC X(40).
           05  BINL-REMARKS               PIC X(120).
           05  BINL-VOYAGE-REF            PIC X(16).
           05  BINL-EFFECTIVE-DATE        PIC 9(8).
           05  BINL-EFFECTIVE-DATE-R REDEFINES BINL-EFFECTIVE-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-UPDATED-TS            PIC X(26).
           05  BINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINL-APPROVED-FLAG         PIC X.
           05  BINL-PERIL-CODE            PIC X(4).
           05  BINL-STATUS-CODE           PIC X(3).
           05  BINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINL-INSURED-NAME          PIC X(60).
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-FILLER          PIC X(20).
