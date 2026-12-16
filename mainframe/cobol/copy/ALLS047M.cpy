      * ==================================================================
      * COPYBOOK : ALLS047M - BALTIC STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS047M.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(10).
           05  ALLS-CARGO-CLASS           PIC X(4).
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-UPDATED-TS            PIC X(26).
           05  ALLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLS-PRIORITY              PIC S9(9) COMP.
           05  ALLS-BROKER-REF            PIC X(14).
           05  ALLS-FILLER          PIC X(26).
