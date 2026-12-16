      * ==================================================================
      * COPYBOOK : RECL0258 - AMER LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL0258.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-REMARKS               PIC X(120).
           05  RECL-STATUS-CODE           PIC X(3).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-APPROVED-FLAG         PIC X.
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-PERIL-CODE            PIC X(4).
           05  RECL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-CREATED-TS            PIC X(26).
           05  RECL-FILLER          PIC X(36).
