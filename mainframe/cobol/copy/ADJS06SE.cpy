      * ==================================================================
      * COPYBOOK : ADJS06SE - NORDIC1STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS06SE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(16).
           05  ADJS-UPDATED-TS            PIC X(26).
           05  ADJS-PERIL-CODE            PIC X(4).
           05  ADJS-CANCELLED-FLAG        PIC X.
           05  ADJS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-VESSEL-NAME           PIC X(40).
           05  ADJS-COUNTRY-CODE          PIC X(2).
           05  ADJS-LINE-COUNT            PIC S9(9) COMP.
           05  ADJS-FILLER          PIC X(30).
