      * ==================================================================
      * COPYBOOK : COMO008U - OFFSHORE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMO008U.
           05  COMO-REC-TYPE        PIC X(2).
           05  COMO-COMMISSION-NO         PIC X(12).
           05  COMO-OFFSHORE-REF          PIC X(10).
           05  COMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMO-CREATED-TS            PIC X(26).
           05  COMO-UPDATED-TS            PIC X(26).
           05  COMO-TREATY-REF            PIC X(12).
           05  COMO-CANCELLED-FLAG        PIC X.
           05  COMO-SURVEYOR-REF          PIC X(12).
           05  COMO-LINE-COUNT            PIC S9(9) COMP.
           05  COMO-FILLER          PIC X(22).
