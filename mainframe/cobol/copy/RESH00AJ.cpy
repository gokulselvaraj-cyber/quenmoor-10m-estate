      * ==================================================================
      * COPYBOOK : RESH00AJ - HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH00AJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(16).
           05  RESH-TREATY-REF            PIC X(12).
           05  RESH-PORT-OF-DISCHARGE     PIC X(5).
           05  RESH-VESSEL-NAME           PIC X(40).
           05  RESH-PRIORITY              PIC S9(9) COMP.
           05  RESH-STATUS-CODE           PIC X(3).
           05  RESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESH-REMARKS               PIC X(120).
           05  RESH-FILLER          PIC X(35).
