      * ==================================================================
      * COPYBOOK : ENDL01PT - AMER LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL01PT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(16).
           05  ENDL-TREATY-REF            PIC X(12).
           05  ENDL-CURRENCY-CODE         PIC X(3).
           05  ENDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDL-VESSEL-NAME           PIC X(40).
           05  ENDL-APPROVED-FLAG         PIC X.
           05  ENDL-SURVEYOR-REF          PIC X(12).
           05  ENDL-PERIL-CODE            PIC X(4).
           05  ENDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-FILLER          PIC X(33).
