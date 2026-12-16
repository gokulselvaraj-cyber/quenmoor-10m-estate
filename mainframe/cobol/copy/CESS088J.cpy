      * ==================================================================
      * COPYBOOK : CESS088J - GULF1STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS088J.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(10).
           05  CESS-CANCELLED-FLAG        PIC X.
           05  CESS-COUNTRY-CODE          PIC X(2).
           05  CESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESS-LINE-COUNT            PIC S9(9) COMP.
           05  CESS-UPDATED-TS            PIC X(26).
           05  CESS-APPROVED-FLAG         PIC X.
           05  CESS-TREATY-REF            PIC X(12).
           05  CESS-FILLER          PIC X(35).
