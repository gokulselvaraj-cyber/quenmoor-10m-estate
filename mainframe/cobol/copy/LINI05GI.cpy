      * ==================================================================
      * COPYBOOK : LINI05GI - EMEA1INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI05GI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(16).
           05  LINI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINI-SURVEYOR-REF          PIC X(12).
           05  LINI-CONTACT-EMAIL         PIC X(80).
           05  LINI-APPROVED-FLAG         PIC X.
           05  LINI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINI-SETTLEMENT-DATE       PIC 9(8).
           05  LINI-SETTLEMENT-DATE-R REDEFINES LINI-SETTLEMENT-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINI-CREATED-TS            PIC X(26).
           05  LINI-UPDATED-TS            PIC X(26).
           05  LINI-FILLER          PIC X(34).
