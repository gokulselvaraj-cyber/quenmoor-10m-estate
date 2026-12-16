      * ==================================================================
      * COPYBOOK : COMS0116 - EMEA STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS0116.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(12).
           05  COMS-UPDATED-TS            PIC X(26).
           05  COMS-QUANTITY              PIC S9(9) COMP.
           05  COMS-LINE-COUNT            PIC S9(9) COMP.
           05  COMS-REMARKS               PIC X(120).
           05  COMS-TREATY-REF            PIC X(12).
           05  COMS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMS-CREATED-BY            PIC X(12).
           05  COMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMS-FILLER          PIC X(34).
