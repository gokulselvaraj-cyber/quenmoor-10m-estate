      * ==================================================================
      * COPYBOOK : CANP06NI - AMER1PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP06NI.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(12).
           05  CANP-LIEN-FLAG             PIC X.
           05  CANP-TREATY-REF            PIC X(12).
           05  CANP-CREATED-BY            PIC X(12).
           05  CANP-LINE-COUNT            PIC S9(9) COMP.
           05  CANP-REMARKS               PIC X(120).
           05  CANP-CANCELLED-FLAG        PIC X.
           05  CANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANP-SURVEYOR-REF          PIC X(12).
           05  CANP-PRIORITY              PIC S9(9) COMP.
           05  CANP-FILLER          PIC X(22).
