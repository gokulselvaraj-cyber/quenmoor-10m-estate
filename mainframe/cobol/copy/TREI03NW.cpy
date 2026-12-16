      * ==================================================================
      * COPYBOOK : TREI03NW - GULF INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI03NW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(16).
           05  TREI-VOYAGE-REF            PIC X(16).
           05  TREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREI-STATUS-CODE           PIC X(3).
           05  TREI-EXPIRY-DATE           PIC 9(8).
           05  TREI-EXPIRY-DATE-R REDEFINES TREI-EXPIRY-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREI-CREATED-TS            PIC X(26).
           05  TREI-EFFECTIVE-DATE        PIC 9(8).
           05  TREI-EFFECTIVE-DATE-R REDEFINES TREI-EFFECTIVE-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREI-VESSEL-NAME           PIC X(40).
           05  TREI-APPROVED-FLAG         PIC X.
           05  TREI-FILLER          PIC X(36).
