      * ==================================================================
      * COPYBOOK : LINM00EU - MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM00EU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(16).
           05  LINM-LINE-COUNT            PIC S9(9) COMP.
           05  LINM-REMARKS               PIC X(120).
           05  LINM-SURVEYOR-REF          PIC X(12).
           05  LINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-PRIORITY              PIC S9(9) COMP.
           05  LINM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINM-SETTLEMENT-DATE       PIC 9(8).
           05  LINM-SETTLEMENT-DATE-R REDEFINES LINM-SETTLEMENT-DATE.
               10  LINM-YYYY  PIC 9(4).
               10  LINM-MM    PIC 99.
               10  LINM-DD    PIC 99.
           05  LINM-FILLER          PIC X(22).
