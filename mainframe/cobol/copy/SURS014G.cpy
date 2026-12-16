      * ==================================================================
      * COPYBOOK : SURS014G - APAC STORAGE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURS014G.
           05  SURS-REC-TYPE        PIC X(2).
           05  SURS-SURVEYOR-NO           PIC X(12).
           05  SURS-STORAGE-REF           PIC X(16).
           05  SURS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURS-CREATED-TS            PIC X(26).
           05  SURS-LINE-COUNT            PIC S9(9) COMP.
           05  SURS-TREATY-REF            PIC X(12).
           05  SURS-PERIL-CODE            PIC X(4).
           05  SURS-CREATED-BY            PIC X(12).
           05  SURS-SURVEYOR-REF          PIC X(12).
           05  SURS-FILLER          PIC X(32).
