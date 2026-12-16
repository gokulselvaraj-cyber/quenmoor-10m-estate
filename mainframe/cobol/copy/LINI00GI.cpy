      * ==================================================================
      * COPYBOOK : LINI00GI - INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI00GI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(12).
           05  LINI-APPROVED-FLAG         PIC X.
           05  LINI-PRIORITY              PIC S9(9) COMP.
           05  LINI-BROKER-REF            PIC X(14).
           05  LINI-STATUS-CODE           PIC X(3).
           05  LINI-CANCELLED-FLAG        PIC X.
           05  LINI-LINE-COUNT            PIC S9(9) COMP.
           05  LINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-FILLER          PIC X(34).
