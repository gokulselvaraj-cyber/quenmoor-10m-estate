      * ==================================================================
      * COPYBOOK : DEPP00E9 - PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP00E9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(16).
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPP-PERIL-CODE            PIC X(4).
           05  DEPP-VOYAGE-REF            PIC X(16).
           05  DEPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPP-UPDATED-TS            PIC X(26).
           05  DEPP-FILLER          PIC X(25).
