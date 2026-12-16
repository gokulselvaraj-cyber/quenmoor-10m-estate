      * ==================================================================
      * COPYBOOK : COMF00R6 - EMEA FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF00R6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(16).
           05  COMF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMF-PRIORITY              PIC S9(9) COMP.
           05  COMF-VESSEL-NAME           PIC X(40).
           05  COMF-UPDATED-TS            PIC X(26).
           05  COMF-LINE-COUNT            PIC S9(9) COMP.
           05  COMF-APPROVED-FLAG         PIC X.
           05  COMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMF-FILLER          PIC X(34).
