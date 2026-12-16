      * ==================================================================
      * COPYBOOK : ADJS040E - BALTIC STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS040E.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(12).
           05  ADJS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-CANCELLED-FLAG        PIC X.
           05  ADJS-APPROVED-FLAG         PIC X.
           05  ADJS-CREATED-TS            PIC X(26).
           05  ADJS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-TREATY-REF            PIC X(12).
           05  ADJS-CONTACT-EMAIL         PIC X(80).
           05  ADJS-FILLER          PIC X(30).
