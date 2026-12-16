      * ==================================================================
      * COPYBOOK : ALLF01PM - AMER FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF01PM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(10).
           05  ALLF-APPROVED-FLAG         PIC X.
           05  ALLF-UPDATED-TS            PIC X(26).
           05  ALLF-CANCELLED-FLAG        PIC X.
           05  ALLF-CREATED-BY            PIC X(12).
           05  ALLF-LINE-COUNT            PIC S9(9) COMP.
           05  ALLF-TREATY-REF            PIC X(12).
           05  ALLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLF-CREATED-TS            PIC X(26).
           05  ALLF-FILLER          PIC X(26).
