      * ==================================================================
      * COPYBOOK : HOLP046Z - BALTIC PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP046Z.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(16).
           05  HOLP-APPROVED-FLAG         PIC X.
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-CURRENCY-CODE         PIC X(3).
           05  HOLP-CREATED-BY            PIC X(12).
           05  HOLP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLP-SURVEYOR-REF          PIC X(12).
           05  HOLP-VOYAGE-REF            PIC X(16).
           05  HOLP-UPDATED-TS            PIC X(26).
           05  HOLP-LINE-COUNT            PIC S9(9) COMP.
           05  HOLP-PERIL-CODE            PIC X(4).
           05  HOLP-FILLER          PIC X(27).
