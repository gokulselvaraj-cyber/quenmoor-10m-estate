      * ==================================================================
      * COPYBOOK : LINL03XI - BALTIC LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL03XI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-BROKER-REF            PIC X(14).
           05  LINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINL-VESSEL-NAME           PIC X(40).
           05  LINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-CANCELLED-FLAG        PIC X.
           05  LINL-APPROVED-FLAG         PIC X.
           05  LINL-SURVEYOR-REF          PIC X(12).
           05  LINL-STATUS-CODE           PIC X(3).
           05  LINL-FILLER          PIC X(22).
