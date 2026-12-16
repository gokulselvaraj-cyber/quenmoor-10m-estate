      * ==================================================================
      * COPYBOOK : TREI04RW - LEVANT INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI04RW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-SURVEYOR-REF          PIC X(12).
           05  TREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREI-CURRENCY-CODE         PIC X(3).
           05  TREI-VESSEL-NAME           PIC X(40).
           05  TREI-PERIL-CODE            PIC X(4).
           05  TREI-APPROVED-FLAG         PIC X.
           05  TREI-TREATY-REF            PIC X(12).
           05  TREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-FILLER          PIC X(36).
