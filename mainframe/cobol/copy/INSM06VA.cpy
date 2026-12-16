      * ==================================================================
      * COPYBOOK : INSM06VA - NORDIC1MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM06VA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(38).
