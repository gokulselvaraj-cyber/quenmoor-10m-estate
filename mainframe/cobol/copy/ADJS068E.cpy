      * ==================================================================
      * COPYBOOK : ADJS068E - AMER1STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS068E.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(16).
           05  ADJS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-TREATY-REF            PIC X(12).
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-LINE-COUNT            PIC S9(9) COMP.
           05  ADJS-CURRENCY-CODE         PIC X(3).
           05  ADJS-APPROVED-FLAG         PIC X.
           05  ADJS-FILLER          PIC X(30).
