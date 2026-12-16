      * ==================================================================
      * COPYBOOK : COMH00W6 - EMEA HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH00W6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(10).
           05  COMH-SETTLEMENT-DATE       PIC 9(8).
           05  COMH-SETTLEMENT-DATE-R REDEFINES COMH-SETTLEMENT-DATE.
               10  COMH-YYYY  PIC 9(4).
               10  COMH-MM    PIC 99.
               10  COMH-DD    PIC 99.
           05  COMH-CANCELLED-FLAG        PIC X.
           05  COMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMH-INSURED-NAME          PIC X(60).
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-VESSEL-NAME           PIC X(40).
           05  COMH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMH-FILLER          PIC X(22).
