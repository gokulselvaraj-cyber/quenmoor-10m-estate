      * ==================================================================
      * COPYBOOK : TREI01FW - APAC INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI01FW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(12).
           05  TREI-TREATY-REF            PIC X(12).
           05  TREI-CURRENCY-CODE         PIC X(3).
           05  TREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREI-LINE-COUNT            PIC S9(9) COMP.
           05  TREI-PRIORITY              PIC S9(9) COMP.
           05  TREI-STATUS-CODE           PIC X(3).
           05  TREI-CREATED-TS            PIC X(26).
           05  TREI-FILLER          PIC X(36).
